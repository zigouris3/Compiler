#include "target_code.h"
#include <iostream>
#include <cassert>
#include <cstring>
#include <iomanip>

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
    generate_ASSIGN,
    generate_ADD,
    generate_SUB,
    generate_MUL,
    generate_DIV,
    generate_MOD,
    generate_UMINUS,
    generate_AND,
    generate_OR,
    generate_NOT,
    generate_IF_EQ,
    generate_IF_NOTEQ,
    generate_IF_LESS,
    generate_IF_LESSEQ,
    generate_IF_GREATER,
    generate_IF_GREATEREQ,
    generate_JUMP,
    generate_CALL,
    generate_PARAM,
    generate_RETURN,
    generate_GETRETVAL,
    generate_FUNCSTART,
    generate_FUNCEND,
    generate_NEWTABLE,
    generate_TABLEGETELEM,
    generate_TABLESETELEM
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
            assert(e->sym);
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
                    assert(0);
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
            arg->type = userfunc_a;
            arg->val = userfuncs_newfunc(e->sym);
            break;
            
        case libraryfunc_e:
            arg->type = libfunc_a;
            arg->val = libfuncs_newused(e->sym->name);
            break;
            
        default:
            assert(0);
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

void emit(vmopcode op, vmarg* arg1, vmarg* arg2, vmarg* result) {
    instruction instr;
    instr.opcode = op;
    
    if (arg1) instr.arg1 = *arg1;
    else reset_operand(&instr.arg1);
    
    if (arg2) instr.arg2 = *arg2;
    else reset_operand(&instr.arg2);
    
    if (result) instr.result = *result;
    else reset_operand(&instr.result);
    
    instr.srcLine = 0; // You can set this from the quad if needed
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

// Generate function implementations
void generate_ADD(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(add_v, &arg1, &arg2, &result);
}

void generate_SUB(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(sub_v, &arg1, &arg2, &result);
}

void generate_MUL(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(mul_v, &arg1, &arg2, &result);
}

void generate_DIV(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(div_v, &arg1, &arg2, &result);
}

void generate_MOD(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    emit(mod_v, &arg1, &arg2, &result);
}

void generate_UMINUS(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_numberoperand(&arg2, -1);
    make_operand(q->result, &result);
    emit(mul_v, &arg1, &arg2, &result);
}

void generate_ASSIGN(quad* q) {
    vmarg arg1, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->result, &result);
    emit(assign_v, &arg1, nullptr, &result);
}

void generate_NOP(quad* q) {
    emit(nop_v, nullptr, nullptr, nullptr);
}

void generate_relational(vmopcode op, quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(op, &arg1, &arg2, &result);
    add_incomplete_jump(instrNo, q->label);
}

void generate_JUMP(quad* q) {
    vmarg result;
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(jump_v, nullptr, nullptr, &result);
    add_incomplete_jump(instrNo, q->label);
}

void generate_IF_EQ(quad* q) {
    generate_relational(jeq_v, q);
}

void generate_IF_NOTEQ(quad* q) {
    generate_relational(jne_v, q);
}

void generate_IF_GREATER(quad* q) {
    generate_relational(jgt_v, q);
}

void generate_IF_GREATEREQ(quad* q) {
    generate_relational(jge_v, q);
}

void generate_IF_LESS(quad* q) {
    generate_relational(jlt_v, q);
}

void generate_IF_LESSEQ(quad* q) {
    generate_relational(jle_v, q);
}

void generate_NOT(quad* q) {
    vmarg arg1, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->result, &result);
    
    // NOT is expanded to: jeq arg1 false +3
    //                     assign false result
    //                     jump +2
    //                     assign true result
    vmarg false_arg, true_arg;
    make_booloperand(&false_arg, false);
    make_booloperand(&true_arg, true);
    
    vmarg label_arg;
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 3;
    
    emit(jeq_v, &arg1, &false_arg, &label_arg);
    emit(assign_v, &false_arg, nullptr, &result);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg);
    emit(assign_v, &true_arg, nullptr, &result);
}

void generate_OR(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    
    // OR is expanded to: jeq arg1 true +4
    //                    jeq arg2 true +3
    //                    assign false result
    //                    jump +2
    //                    assign true result
    vmarg true_arg, false_arg;
    make_booloperand(&true_arg, true);
    make_booloperand(&false_arg, false);
    
    vmarg label_arg;
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 4;
    
    emit(jeq_v, &arg1, &true_arg, &label_arg);
    label_arg.val = nextinstructionlabel() + 3;
    emit(jeq_v, &arg2, &true_arg, &label_arg);
    emit(assign_v, &false_arg, nullptr, &result);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg);
    emit(assign_v, &true_arg, nullptr, &result);
}

void generate_AND(quad* q) {
    vmarg arg1, arg2, result;
    make_operand(q->arg1, &arg1);
    make_operand(q->arg2, &arg2);
    make_operand(q->result, &result);
    
    // AND is expanded to: jeq arg1 false +4
    //                     jeq arg2 false +3
    //                     assign true result
    //                     jump +2
    //                     assign false result
    vmarg true_arg, false_arg;
    make_booloperand(&true_arg, true);
    make_booloperand(&false_arg, false);
    
    vmarg label_arg;
    label_arg.type = label_a;
    label_arg.val = nextinstructionlabel() + 4;
    
    emit(jeq_v, &arg1, &false_arg, &label_arg);
    label_arg.val = nextinstructionlabel() + 3;
    emit(jeq_v, &arg2, &false_arg, &label_arg);
    emit(assign_v, &true_arg, nullptr, &result);
    
    label_arg.val = nextinstructionlabel() + 2;
    emit(jump_v, nullptr, nullptr, &label_arg);
    emit(assign_v, &false_arg, nullptr, &result);
}

void generate_PARAM(quad* q) {
    vmarg arg1;
    make_operand(q->arg1, &arg1);
    emit(pusharg_v, &arg1, nullptr, nullptr);
}

void generate_CALL(quad* q) {
    vmarg func;
    make_operand(q->arg1, &func);
    emit(call_v, &func, nullptr, nullptr);
}

void generate_GETRETVAL(quad* q) {
    vmarg result;
    make_operand(q->result, &result);
    emit(assign_v, nullptr, nullptr, &result);
    
    vmarg retval;
    make_retvaloperand(&retval);
    instructions[currInstr - 1].arg1 = retval;
}

void generate_FUNCSTART(quad* q) {
    Symbol* f = q->result->sym;
    f->aux_quad_val = nextinstructionlabel();
    
    funcstack.push_back(std::vector<unsigned>());
    
    vmarg func;
    make_operand(q->result, &func);
    emit(funcenter_v, &func, nullptr, nullptr);
}

void generate_RETURN(quad* q) {
    vmarg retval;
    make_retvaloperand(&retval);
    
    vmarg arg1;
    if (q->result) {
        make_operand(q->result, &arg1);
    } else {
        reset_operand(&arg1);
    }
    
    emit(assign_v, &arg1, nullptr, &retval);
    
    // Add jump to return list
    vmarg result;
    result.type = label_a;
    result.val = 0;
    
    unsigned instrNo = nextinstructionlabel();
    emit(jump_v, nullptr, nullptr, &result);
    
    if (!funcstack.empty()) {
        funcstack.back().push_back(instrNo);
    }
}

void generate_FUNCEND(quad* q) {
    // Patch return jumps
    if (!funcstack.empty()) {
        auto& returnList = funcstack.back();
        for (unsigned instrNo : returnList) {
            instructions[instrNo].result.val = nextinstructionlabel();
        }
        funcstack.pop_back();
    }
    
    vmarg func;
    make_operand(q->result, &func);
    emit(funcexit_v, &func, nullptr, nullptr);
}

void generate_NEWTABLE(quad* q) {
    vmarg result;
    make_operand(q->result, &result);
    emit(newtable_v, nullptr, nullptr, &result);
}

void generate_TABLEGETELEM(quad* q) {
    vmarg table, index, result;
    make_operand(q->arg1, &table);
    make_operand(q->arg2, &index);
    make_operand(q->result, &result);
    emit(tablegetelem_v, &table, &index, &result);
}

void generate_TABLESETELEM(quad* q) {
    vmarg table, index, value;
    make_operand(q->arg1, &table);
    make_operand(q->arg2, &index);
    make_operand(q->result, &value);
    emit(tablesetelem_v, &table, &index, &value);
}

// Main generation functions
void generate() {
    for (unsigned i = 0; i < currQuad; ++i) {
        quad* q = &quads[i];
        q->taddress = nextinstructionlabel();
        generators[q->op](q);
    }
    
    patch_incomplete_jumps();
}

void generate_all() {
    // Initialize instruction vector
    instructions.reserve(1024);
    totalInstr = 1024;
    
    // Generate all instructions
    generate();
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
        file.write(reinterpret_cast<const char*>(&instr.opcode), sizeof(instr.opcode));
        
        // Write operands
        file.write(reinterpret_cast<const char*>(&instr.result.type), sizeof(instr.result.type));
        file.write(reinterpret_cast<const char*>(&instr.result.val), sizeof(instr.result.val));
        
        file.write(reinterpret_cast<const char*>(&instr.arg1.type), sizeof(instr.arg1.type));
        file.write(reinterpret_cast<const char*>(&instr.arg1.val), sizeof(instr.arg1.val));
        
        file.write(reinterpret_cast<const char*>(&instr.arg2.type), sizeof(instr.arg2.type));
        file.write(reinterpret_cast<const char*>(&instr.arg2.val), sizeof(instr.arg2.val));
        
        file.write(reinterpret_cast<const char*>(&instr.srcLine), sizeof(instr.srcLine));
    }
    
    // Global variables count
    unsigned globalCount = programVarOffset;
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
    
    for (unsigned i = 0; i < currInstr; ++i) {
        out << std::setw(4) << i << ": ";
        out << std::setw(15) << opcodeNames[instructions[i].opcode] << " ";
        
        print_vmarg(instructions[i].result);
        out << " ";
        print_vmarg(instructions[i].arg1);
        out << " ";
        print_vmarg(instructions[i].arg2);
        out << " (line " << instructions[i].srcLine << ")\n";
    }
    
    out.close();
}