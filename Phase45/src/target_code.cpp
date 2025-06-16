#include "target_code.h"
#include <iostream>
#include <cassert>
#include <cstring>
#include <iomanip>
static std::vector<vmarg> param_buffer;
std::vector<int> instrToQuad;

// Extern declaration for quads vector
extern std::vector<quad> quads;

// Global definitions
std::vector<double> numConsts;
std::vector<std::string> stringConsts;
std::vector<std::string> namedLibfuncs;
std::vector<userfunc> userFuncs;

std::unordered_map<double, unsigned> numConstsMap;
std::unordered_map<std::string, unsigned> stringConstsMap;
std::unordered_map<std::string, unsigned> namedLibfuncsMap;
std::unordered_map<std::string, unsigned> userFuncsMap;

std::vector<instruction> instructions;
unsigned totalInstr = 0;
unsigned currInstr = 0;

std::vector<incomplete_jump> incompleteJumps;
std::vector<std::vector<unsigned>> funcstack;

// Function pointer array for generate functions
typedef void (*generator_func_t)(quad*);
generator_func_t generators[] = {
    generate_ASSIGN,        // 0: assign
    generate_ADD,           // 1: add
    generate_SUB,           // 2: sub
    generate_MUL,           // 3: mul
    generate_DIV,           // 4: divi
    generate_MOD,           // 5: mod
    generate_UMINUS,        // 6: uminus
    generate_AND,           // 7: and_
    generate_OR,            // 8: or_
    generate_NOT,           // 9: not_
    generate_IF_EQ,         // 10: if_eq
    generate_IF_NOTEQ,      // 11: if_noteq
    generate_IF_LESS,       // 12: if_less
    generate_IF_LESSEQ,     // 13: if_lesseq
    generate_IF_GREATER,    // 14: if_greater
    generate_IF_GREATEREQ,  // 15: if_greatereq
    generate_JUMP,          // 16: jump
    generate_CALL,          // 17: call
    generate_PARAM,         // 18: param
    generate_RETURN,        // 19: ret  <-- THIS WAS MISSING!
    generate_GETRETVAL,     // 20: getretval
    generate_FUNCSTART,     // 21: funcstart
    generate_FUNCEND,       // 22: funcend
    generate_NEWTABLE,      // 23: tablecreate
    generate_TABLEGETELEM,  // 24: tablegetelem
    generate_TABLESETELEM   // 25: tablesetelem
};
// Constant handling functions
unsigned consts_newnumber(double n) {
    auto it = numConstsMap.find(n);
    if (it != numConstsMap.end()) {
        return it->second;
    }
    
    unsigned index = numConsts.size();
    numConsts.push_back(n);
    numConstsMap[n] = index;
    return index;
}

unsigned consts_newstring(const std::string& s) {
    auto it = stringConstsMap.find(s);
    if (it != stringConstsMap.end()) {
        return it->second;
    }
    
    unsigned index = stringConsts.size();
    stringConsts.push_back(s);
    stringConstsMap[s] = index;
    return index;
}

unsigned libfuncs_newused(const std::string& s) {
    auto it = namedLibfuncsMap.find(s);
    if (it != namedLibfuncsMap.end()) {
        return it->second;
    }
    
    unsigned index = namedLibfuncs.size();
    namedLibfuncs.push_back(s);
    namedLibfuncsMap[s] = index;
    return index;
}

unsigned userfuncs_newfunc(Symbol* sym) {
    if (!sym) {
        std::cerr << "Error: null symbol passed to userfuncs_newfunc" << std::endl;
        return 0;  // Return a default value
    }
    
    auto it = userFuncsMap.find(sym->name);
    if (it != userFuncsMap.end()) {
        return it->second;
    }
    
    unsigned index = userFuncs.size();
    userfunc f;
    f.id = sym->name;
    f.address = sym->aux_quad_val;
    f.localSize = sym->totalLocals;
    userFuncs.push_back(f);
    userFuncsMap[sym->name] = index;
    return index;
}
// Operand creation functions
void reset_operand(vmarg* arg) {
    arg->type = nil_a;
    arg->val = 0;
}

void make_operand(expr* e, vmarg* arg) {
    if (!e) {
        reset_operand(arg);
        return;
    }
    
    switch (e->type) {
        case var_e:
        case tableitem_e:
        case arithexpr_e:
        case boolexpr_e:
        case assignexpr_e:
        case newtable_e:
            if (!e->sym) {
                std::cerr << "Error: null symbol in expression of type " << e->type << std::endl;
                reset_operand(arg);
                return;
            }
            switch (e->sym->space) {
                case programvar:
                    arg->type = global_a;
                    arg->val = e->sym->offset;
                    break;
                case functionlocal:
                    arg->type = local_a;
                    arg->val = e->sym->offset;
                    break;
                case formalarg:
                    arg->type = formal_a;
                    arg->val = e->sym->offset;
                    break;
                default:
                    std::cerr << "Error: unknown space type " << e->sym->space << std::endl;
                    reset_operand(arg);
            }
            break;
            
        case constbool_e:
            arg->type = bool_a;
            arg->val = e->boolConst;
            break;
            
        case conststring_e:
            arg->type = string_a;
            arg->val = consts_newstring(e->strConst);
            break;
            
        case constnum_e:
            arg->type = number_a;
            arg->val = consts_newnumber(e->numConst);
            break;
            
        case nil_e:
            arg->type = nil_a;
            arg->val = 0;
            break;
            
        case programfunc_e:
            if (!e->sym) {
                std::cerr << "Error: null symbol for program function" << std::endl;
                reset_operand(arg);
                return;
            }
            arg->type = userfunc_a;
            arg->val = userfuncs_newfunc(e->sym);
            break;
            
        case libraryfunc_e:
            if (!e->sym) {
                std::cerr << "Error: null symbol for library function" << std::endl;
                reset_operand(arg);
                return;
            }
            arg->type = libfunc_a;
            arg->val = libfuncs_newused(e->sym->name);
            break;
            
        default:
            std::cerr << "Error: unknown expression type " << e->type << " in make_operand" << std::endl;
            reset_operand(arg);
    }
}

void make_numberoperand(vmarg* arg, double val) {
    arg->type = number_a;
    arg->val = consts_newnumber(val);
}

void make_booloperand(vmarg* arg, bool val) {
    arg->type = bool_a;
    arg->val = val;
}

void make_retvaloperand(vmarg* arg) {
    arg->type = retval_a;
    arg->val = 0;
}

// Instruction emission
void expand_instructions() {
    assert(totalInstr == instructions.size());
    instruction* p = new instruction[totalInstr * 2];
    for (unsigned i = 0; i < currInstr; ++i) {
        p[i] = instructions[i];
    }
    instructions.clear();
    instructions.reserve(totalInstr * 2);
    for (unsigned i = 0; i < totalInstr * 2; ++i) {
        if (i < currInstr) {
            instructions.push_back(p[i]);
        } else {
            instructions.push_back(instruction{});
        }
    }
    delete[] p;
    totalInstr *= 2;
}

void emit_instruction(instruction* instr) {
    if (currInstr == totalInstr) {
        expand_instructions();
    }
    
    instructions[currInstr++] = *instr;
}

void emit(vmopcode op, vmarg* arg1, vmarg* arg2, vmarg* result, unsigned line) {
    instruction instr;
    instr.opcode = op;
    
    if (arg1) instr.arg1 = *arg1;
    else reset_operand(&instr.arg1);
    
    if (arg2) instr.arg2 = *arg2;
    else reset_operand(&instr.arg2);
    
    if (result) instr.result = *result;
    else reset_operand(&instr.result);
    
    instr.srcLine = line;  // Now using the passed line number
    emit_instruction(&instr);
}   

unsigned nextinstructionlabel() {
    return currInstr;
}

// Jump handling
void add_incomplete_jump(unsigned instrNo, unsigned iaddress) {
    incomplete_jump ij;
    ij.instrNo = instrNo;
    ij.iaddress = iaddress;
    incompleteJumps.push_back(ij);
}

void patch_incomplete_jumps() {
    for (const auto& ij : incompleteJumps) {
        if (ij.iaddress >= currQuad) {
            instructions[ij.instrNo].result.type = label_a;
            instructions[ij.instrNo].result.val = currInstr;
        } else {
            quad* q = &quads[ij.iaddress];
            instructions[ij.instrNo].result.type = label_a;
            instructions[ij.instrNo].result.val = q->taddress;
        }
    }
}
void generate_ADD(quad* q) {
    vmarg arg1, arg2, result;
    memset(&arg1, 0, sizeof(vmarg));
    memset(&arg2, 0, sizeof(vmarg));
    memset(&result, 0, sizeof(vmarg));
    
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    
    // Debug check
    if (arg1.type == 0 || arg2.type == 0 || result.type == 0) {
        std::cerr << "ERROR: generate_ADD created instruction with label operand!" << std::endl;
    }
    
    emit(add_v, &arg1, &arg2, &result, q->line);
}
void generate_SUB(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(sub_v, &arg1, &arg2, &result, q->line);
}

void generate_MUL(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(mul_v, &arg1, &arg2, &result, q->line);
}

void generate_DIV(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(div_v, &arg1, &arg2, &result, q->line);
}

void generate_MOD(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(mod_v, &arg1, &arg2, &result, q->line);
}

void generate_UMINUS(quad* q) {
    vmarg arg1{}, result{};
    make_operand(q->arg1, &arg1);
    make_operand(q->result, &result);
    // true unary minus — VM will check for number and error if not
    emit(uminus_v, &arg1, nullptr, &result, q->line);
}

void generate_ASSIGN(quad* q) {
    vmarg arg1{}, result{};
    make_operand(q->arg1, &arg1);
    make_operand(q->result, &result);

    // Prevent string -> non-string assignments from polluting temporaries
    if (arg1.type == string_a && result.type == number_a) {
        std::cerr << "FATAL: Assigning string to number at line " << q->line << std::endl;
        std::exit(1); // prevent VM runtime error
    }

    emit(assign_v, &arg1, nullptr, &result, q->line);
}



void generate_NOP(quad* q) {
    emit(nop_v, nullptr, nullptr, nullptr, q->line);
}

void generate_relational(vmopcode op, quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(op, &arg1, &arg2, &result, q->line);
    add_incomplete_jump(instrNo, q->label);
}

void generate_JUMP(quad* q) {
    vmarg result{};  // Initialize to zero
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(jump_v, nullptr, nullptr, &result, q->line);
    add_incomplete_jump(instrNo, q->label);
}

void generate_NOT(quad* q) {
    vmarg arg1{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->result, &result);
    
    vmarg false_arg{}, true_arg{};  // Initialize to zero
    make_booloperand(&false_arg, false);
    make_booloperand(&true_arg, true);
    
    vmarg label_arg{};  // Initialize to zero
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 3;
    
    emit(jeq_v, &arg1, &false_arg, &label_arg, q->line);
    emit(assign_v, &false_arg, nullptr, &result, q->line);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg, q->line);
    emit(assign_v, &true_arg, nullptr, &result, q->line);
}

void generate_OR(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    
    vmarg true_arg{}, false_arg{};  // Initialize to zero
    make_booloperand(&true_arg, true);
    make_booloperand(&false_arg, false);
    
    vmarg label_arg{};  // Initialize to zero
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 4;
    
    emit(jeq_v, &arg1, &true_arg, &label_arg, q->line);
    label_arg.val = nextinstructionlabel() + 3;
    emit(jeq_v, &arg2, &true_arg, &label_arg, q->line);
    emit(assign_v, &false_arg, nullptr, &result, q->line);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg, q->line);
    emit(assign_v, &true_arg, nullptr, &result, q->line);
}

void generate_AND(quad* q) {
    vmarg arg1{}, arg2{}, result{};  // Initialize to zero
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    
    vmarg true_arg{}, false_arg{};  // Initialize to zero
    make_booloperand(&true_arg, true);
    make_booloperand(&false_arg, false);
    
    vmarg label_arg{};  // Initialize to zero
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 4;
    
    emit(jeq_v, &arg1, &false_arg, &label_arg, q->line);
    label_arg.val = nextinstructionlabel() + 3;
    emit(jeq_v, &arg2, &false_arg, &label_arg, q->line);
    emit(assign_v, &true_arg, nullptr, &result, q->line);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg, q->line);
    emit(assign_v, &false_arg, nullptr, &result, q->line);
}


void generate_PARAM(quad* q)
{
    vmarg v{};
    if (q->arg1)                    // ordinary “param expr”
        make_operand(q->arg1, &v);
    else                            // value lives in result
        make_operand(q->result, &v);

    param_buffer.push_back(v);
}

void generate_CALL(quad* q)
{
    /* 1. push actuals: right-to-left order is already
       encoded in param_buffer – just keep that order    */
    for (auto it = param_buffer.begin(); it != param_buffer.end(); ++it)
        emit(pusharg_v, &*it, nullptr, nullptr, q->line);

    param_buffer.clear();

    /* 2. the call itself */
    vmarg func{};
    make_operand(q->arg1, &func);
    emit(call_v, &func, nullptr, nullptr, q->line);
}


void generate_GETRETVAL(quad* q) {
    vmarg result{};  // Initialize to zero
    make_operand(q->result, &result);
    emit(assign_v, nullptr, nullptr, &result, q->line);
    
    vmarg retval{};  // Initialize to zero
    make_retvaloperand(&retval);
    instructions[currInstr - 1].arg1 = retval;
}

void generate_FUNCSTART(quad* q) {
    if (!q->result || !q->result->sym) {
        std::cerr << "Error: NULL function symbol in FUNCSTART at line "
                  << q->line << std::endl;
        return;
    }
    Symbol* f = q->result->sym;
    f->aux_quad_val = nextinstructionlabel();
    
    funcstack.push_back(std::vector<unsigned>());
    
    vmarg func{};  // Initialize to zero
    make_operand(q->result, &func);
    emit(funcenter_v, &func, nullptr, nullptr, q->line);
}

void generate_RETURN(quad* q) {
    vmarg retval{};  // Initialize to zero
    make_retvaloperand(&retval);
    
    vmarg arg1{};  // Initialize to zero
    if (q->result) {
        make_operand(q->result, &arg1);
    } else {
        reset_operand(&arg1);
    }
    
    emit(assign_v, &arg1, nullptr, &retval, q->line);
    
    vmarg result{};  // Initialize to zero
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(jump_v, nullptr, nullptr, &result, q->line);
    
    if (!funcstack.empty()) {
        funcstack.back().push_back(instrNo);
    }
}

void generate_FUNCEND(quad* q) {
    if (!funcstack.empty()) {
        auto& returnList = funcstack.back();
        for (unsigned instrNo : returnList) {
            instructions[instrNo].result.val = nextinstructionlabel();
        }
        funcstack.pop_back();
    }
    
    vmarg func{};  // Initialize to zero
    make_operand(q->result, &func);
    emit(funcexit_v, &func, nullptr, nullptr, q->line);
}

void generate_NEWTABLE(quad* q) {
    vmarg result{};  // Initialize to zero
    make_operand(q->result, &result);
    emit(newtable_v, nullptr, nullptr, &result, q->line);
}

void generate_TABLEGETELEM(quad* q) {
    vmarg table{}, index{}, result{};  // Initialize to zero
    make_operand(q->arg1, &table);
    make_operand(q->arg2, &index);
    make_operand(q->result, &result);
    emit(tablegetelem_v, &table, &index, &result, q->line);
}

void generate_TABLESETELEM(quad* q) {
    vmarg table{}, index{}, value{};  // Initialize to zero
    make_operand(q->arg1, &table);
    make_operand(q->arg2, &index);
    make_operand(q->result, &value);
    emit(tablesetelem_v, &table, &index, &value, q->line);
}
void generate_IF_EQ(quad* q) {
    generate_relational(jeq_v, q);
}

void generate_IF_NOTEQ(quad* q) {
    generate_relational(jne_v, q);
}

void generate_IF_LESS(quad* q) {
    generate_relational(jlt_v, q);
}

void generate_IF_LESSEQ(quad* q) {
    generate_relational(jle_v, q);
}

void generate_IF_GREATER(quad* q) {
    generate_relational(jgt_v, q);
}

void generate_IF_GREATEREQ(quad* q) {
    generate_relational(jge_v, q);
}

bool vmargs_equal(const vmarg& a, const vmarg& b) {
    return a.type == b.type && a.val == b.val;
}

// Check if an instruction is a simple assignment (no computation)
bool is_simple_assign(const instruction& instr) {
    return instr.opcode == assign_v;
}

// Check if a vmarg is used in an instruction
bool uses_vmarg(const instruction& instr, const vmarg& arg) {
    if (instr.opcode == assign_v && vmargs_equal(instr.arg1, arg)) return true;
    if (vmargs_equal(instr.arg1, arg)) return true;
    if (vmargs_equal(instr.arg2, arg)) return true;
    return false;
}

// Check if a vmarg is modified by an instruction
bool modifies_vmarg(const instruction& instr, const vmarg& arg) {
    // Only check if result is the same variable
    // Don't check for assigns since they modify their result
    return vmargs_equal(instr.result, arg);
}

// Peephole optimization pass
void peephole_optimize() {
    std::vector<instruction> optimized;
    optimized.reserve(instructions.size());
    
    for (unsigned i = 0; i < currInstr; ++i) {
        instruction& curr = instructions[i];
        bool skip = false;
        
        // Pattern 1: Redundant assignment (assign X to Y, then assign Y to Z where X could go directly to Z)
        if (i + 1 < currInstr && 
            is_simple_assign(curr) && 
            is_simple_assign(instructions[i + 1])) {
            
            instruction& next = instructions[i + 1];
            
            // Check if current assigns to a temp that's immediately used only once
            if (curr.result.type == global_a && 
                vmargs_equal(next.arg1, curr.result)) {
                
                // Check if the temp is not used anywhere else in the next few instructions
                bool temp_used_elsewhere = false;
                for (unsigned j = i + 2; j < std::min(i + 10, currInstr); ++j) {
                    if (uses_vmarg(instructions[j], curr.result) || 
                        modifies_vmarg(instructions[j], curr.result)) {
                        temp_used_elsewhere = true;
                        break;
                    }
                }
                
                if (!temp_used_elsewhere) {
                    // Merge the assignments: curr.arg1 -> next.result
                    instruction merged = next;
                    merged.arg1 = curr.arg1;
                    optimized.push_back(merged);
                    i++; // Skip the next instruction
                    skip = true;
                }
            }
        }
        
        // Pattern 2: Assignment to itself (X = X)
        if (is_simple_assign(curr) && vmargs_equal(curr.arg1, curr.result)) {
            skip = true;
        }
        
        // Pattern 3: Dead store elimination
        // If we assign to a variable that's immediately overwritten without being read
        if (i + 1 < currInstr && is_simple_assign(curr)) {
            bool dead_store = true;
            
            // Check if result is used before being overwritten
            for (unsigned j = i + 1; j < std::min(i + 5, currInstr); ++j) {
                if (uses_vmarg(instructions[j], curr.result)) {
                    dead_store = false;
                    break;
                }
                if (modifies_vmarg(instructions[j], curr.result)) {
                    // It's overwritten without being used
                    break;
                }
            }
            
            if (dead_store && i + 1 < currInstr && 
                modifies_vmarg(instructions[i + 1], curr.result)) {
                skip = true;
            }
        }
        
        if (!skip) {
            optimized.push_back(curr);
        }
    }
    
    // Replace instructions with optimized version
    instructions = optimized;
    currInstr = optimized.size();
    
    // Update instruction addresses after optimization
    for (unsigned i = 0; i < currInstr; ++i) {
        // Update jump targets
        if (instructions[i].result.type == label_a) {
            // This is more complex - would need to maintain a mapping
            // For now, we'll skip jump target updates
        }
    }
}


// Main generation functions
void generate() {
    instrToQuad.resize(quads.size() * 10, -1);  // Estimate max instructions
    
    std::cerr << "Starting code generation for " << currQuad << " quads" << std::endl;
    
    for (unsigned i = 0; i < currQuad; ++i) {
        quad* q = &quads[i];
        
        // // Debug output
        // std::cerr << "Processing quad " << i << ": " << iopcodeToString[q->op];
        // if (q->result && q->result->sym) {
        //     std::cerr << " result=" << q->result->sym->name;
        // }
        // if (q->arg1 && q->arg1->sym) {
        //     std::cerr << " arg1=" << q->arg1->sym->name;
        // }
        // if (q->arg2 && q->arg2->sym) {
        //     std::cerr << " arg2=" << q->arg2->sym->name;
        // }
        // std::cerr << std::endl;
        
        q->taddress = nextinstructionlabel();
        
        // Track which quad generated this instruction
        unsigned startInstr = currInstr;
        
        // Check if generator function exists for this opcode
        if (q->op >= sizeof(generators)/sizeof(generators[0])) {
            std::cerr << "Error: Invalid opcode " << q->op << " at quad " << i << std::endl;
            continue;
        }
        
        generators[q->op](q);
        unsigned endInstr = currInstr;
        
        // Mark all instructions generated by this quad
        for (unsigned j = startInstr; j < endInstr; ++j) {
            if (j < instrToQuad.size()) {
                instrToQuad[j] = i;
            }
        }
    }
    
    std::cerr << "Patching incomplete jumps..." << std::endl;
    patch_incomplete_jumps();
    std::cerr << "Code generation complete!" << std::endl;
}


void generate_all() {
    try {
        
        instructions.reserve(1024);
        totalInstr = 1024;
        
       
        generate();
        
        // Check for invalid instructions
        
        for (unsigned i = 0; i < currInstr; ++i) {
            instruction& instr = instructions[i];
            
            // Check arithmetic operations
            if (instr.opcode >= add_v && instr.opcode <= mod_v) {
                if (instr.result.type == 0 || instr.arg1.type == 0 || instr.arg2.type == 0) {
                    std::cerr << "ERROR: Arithmetic instruction " << i 
                              << " has label operand! opcode=" << instr.opcode
                              << " result.type=" << (int)instr.result.type
                              << " arg1.type=" << (int)instr.arg1.type
                              << " arg2.type=" << (int)instr.arg2.type << std::endl;
                              
                    // Find which quad generated this
                    if (i < instrToQuad.size() && instrToQuad[i] >= 0) {
                        std::cerr << "  Generated from quad " << instrToQuad[i] << std::endl;
                    }
                }
            }
        }
        
        
        
        // Skip optimization for now
        // peephole_optimize();
        
    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION in generate_all: " << e.what() << std::endl;
        throw;
    }
}

// Binary file generation
void generate_binary_file(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return;
    }
    
    // Magic number
    unsigned magic = 340200501;
    file.write(reinterpret_cast<const char*>(&magic), sizeof(magic));
    
    // String constants
    unsigned strCount = stringConsts.size();
    file.write(reinterpret_cast<const char*>(&strCount), sizeof(strCount));
    for (const auto& str : stringConsts) {
        unsigned len = str.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(str.c_str(), len);
    }
    
    // Number constants
    unsigned numCount = numConsts.size();
    file.write(reinterpret_cast<const char*>(&numCount), sizeof(numCount));
    for (double num : numConsts) {
        file.write(reinterpret_cast<const char*>(&num), sizeof(num));
    }
    
    // User functions
    unsigned funcCount = userFuncs.size();
    file.write(reinterpret_cast<const char*>(&funcCount), sizeof(funcCount));
    for (const auto& func : userFuncs) {
        file.write(reinterpret_cast<const char*>(&func.address), sizeof(func.address));
        file.write(reinterpret_cast<const char*>(&func.localSize), sizeof(func.localSize));
        unsigned len = func.id.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(func.id.c_str(), len);
    }
    
    // Library functions
    unsigned libCount = namedLibfuncs.size();
    file.write(reinterpret_cast<const char*>(&libCount), sizeof(libCount));
    for (const auto& libfunc : namedLibfuncs) {
        unsigned len = libfunc.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(libfunc.c_str(), len);
    }
    
    // Instructions
      file.write(reinterpret_cast<const char*>(&currInstr), sizeof(currInstr));
    for (unsigned i = 0; i < currInstr; ++i) {
        instruction& instr = instructions[i];
        
        // Write opcode as unsigned char
        unsigned char op = static_cast<unsigned char>(instr.opcode);
        file.write(reinterpret_cast<const char*>(&op), sizeof(unsigned char));
        
        // Write result vmarg
        file.write(reinterpret_cast<const char*>(&instr.result.type), sizeof(unsigned char));
        file.write(reinterpret_cast<const char*>(&instr.result.val), sizeof(unsigned));
        
        // Write arg1 vmarg
        file.write(reinterpret_cast<const char*>(&instr.arg1.type), sizeof(unsigned char));
        file.write(reinterpret_cast<const char*>(&instr.arg1.val), sizeof(unsigned));
        
        // Write arg2 vmarg
        file.write(reinterpret_cast<const char*>(&instr.arg2.type), sizeof(unsigned char));
        file.write(reinterpret_cast<const char*>(&instr.arg2.val), sizeof(unsigned));
        
        // Write source line
        file.write(reinterpret_cast<const char*>(&instr.srcLine), sizeof(unsigned));
    }
    
    unsigned globalCount = programVarOffset;   // was: only the non-_t vars

    file.write(reinterpret_cast<const char*>(&globalCount), sizeof(globalCount));
        
    file.close();
}

// Debug: Print instructions in text format
void print_instructions() {
    std::ofstream out("target.txt");
    if (!out.is_open()) {
        std::cerr << "Error: Cannot open target.txt for writing\n";
        return;
    }
    
    const char* opcodeNames[] = {
        "assign", "add", "sub", "mul", "div", "mod",
        "uminus", "and", "or", "not", "jeq", "jne",
        "jle", "jge", "jlt", "jgt", "jump", "call",
        "pusharg", "funcenter", "funcexit", "newtable",
        "tablegetelem", "tablesetelem", "nop"
    };
    
    const char* typeNames[] = {
        "label", "global", "formal", "local", "number",
        "string", "bool", "nil", "userfunc", "libfunc", "retval"
    };
    
    auto print_vmarg = [&](const vmarg& arg) {
        out << typeNames[arg.type] << ":";
        switch (arg.type) {
            case number_a:
                out << numConsts[arg.val];
                break;
            case string_a:
                out << "\"" << stringConsts[arg.val] << "\"";
                break;
            case bool_a:
                out << (arg.val ? "true" : "false");
                break;
            case userfunc_a:
                out << userFuncs[arg.val].id;
                break;
            case libfunc_a:
                out << namedLibfuncs[arg.val];
                break;
            default:
                out << arg.val;
        }
    };
    
    // Track when we start a new source line
    unsigned int lastSourceLine = -1;
    
    for (unsigned i = 0; i < currInstr; ++i) {
        instruction& instr = instructions[i];
        
        // Add comment when source line changes
        if (instr.srcLine != lastSourceLine && instr.srcLine > 0) {
            out << "\n// Source line " << instr.srcLine << "\n";
            lastSourceLine = instr.srcLine;
        }
        
        // If we have quad mapping, show which quad generated this
        if (i < instrToQuad.size() && instrToQuad[i] >= 0) {
            quad* q = &quads[instrToQuad[i]];
            out << "// From quad " << (instrToQuad[i] + 1) << ": " 
                << iopcodeToString[q->op] << "\n";
        }
        
        out << std::setw(4) << i << ": ";
        out << std::setw(15) << opcodeNames[instr.opcode] << " ";
        
        print_vmarg(instr.result);
        out << " ";
        print_vmarg(instr.arg1);
        out << " ";
        print_vmarg(instr.arg2);
        out << " (line " << instr.srcLine << ")\n";
    }
    
    out.close();
}