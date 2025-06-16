#include "quads.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>    // for boolalpha
#include <cmath>      // for floor()

std::vector<quad> quads;
unsigned currQuad = 0;
unsigned tempCounter = 0;
extern int yylineno;  
extern SymbolTable symbolTable;


// Definitions for opcode→string mapping (must match enum order)
const char* iopcodeToString[] = {
    "assign", "add",    "sub",   "mul",      "div",       "mod",
    "uminus", "and",    "or",    "not",      "if_eq",     "if_noteq",
    "if_less","if_lesseq","if_greater","if_greatereq",
    "jump",   "call",   "param", "return",   "getretval",
    "funcstart","funcend","tablecreate","tablegetelem","tablesetelem"
};

void check_arith(expr* e, const char* op) {
    if (!e) {
        std::cerr << "Error at line " << yylineno
                  << ": null operand for '" << op << "'\n";
        
    }
    switch (e->type) {
      case constnum_e:
      case arithexpr_e:
      case var_e:
      case tableitem_e:
        // all OK
        break;
      default:
        std::cerr << "Error at line " << yylineno
                  << ": operator '" << op
                  << "' applied to non-numeric operand\n";
        
    }
}


// Create a fresh expression node
expr* newexpr(expr_t type) {
    expr* e = new expr();
    e->type     = type;
    e->sym      = nullptr;
    e->index    = nullptr;
    e->numConst = 0.0;
    e->boolConst= false;
    e->strConst.clear();

    e->truelist = nullptr;
    e->falselist = nullptr;
    e->nextlist = nullptr;
    e->breaklist = nullptr;
    e->continuelist = nullptr;
    
    return e;
}

unsigned nextquad() {
    return currQuad;
}

quad_list* newlist(unsigned quad) {
    quad_list* list = new quad_list();
    list->push_back(quad);
    return list;
}



quad_list* merge(quad_list* list1, quad_list* list2) {
    if (!list1 && !list2) return nullptr;
    if (!list1) return list2 ? new quad_list(*list2) : nullptr;
    if (!list2) return list1 ? new quad_list(*list1) : nullptr;

    quad_list* result = new quad_list(*list1);
    result->insert(result->end(), list2->begin(), list2->end());
    return result;
}

void backpatch(quad_list* list, unsigned label) {
    if (!list || list->empty()) return;
    
    for (unsigned quad_idx : *list) {
        patchlabel(quad_idx, label);
    }
}

void patchlabel(unsigned quad_idx, unsigned label) {
    if (quad_idx >= quads.size()) {
        std::cerr << "WARN: patchlabel: quad_idx " << quad_idx << " out of bounds (size " << quads.size() << ")" << std::endl;
        return;
    }
    // NEW: Store target in label field instead of result field
    quads[quad_idx].label = label;
}


expr* lvalue_expr(Symbol* sym) {
    expr* e = new expr();
    memset(e, 0, sizeof(expr));
    e->sym = sym;
    switch (sym->type) {
    case SymbolType::GLOBAL_VAR:
    case SymbolType::LOCAL_VAR:
    case SymbolType::FORMAL_ARG:
        e->type = var_e;
        break;
    case SymbolType::USER_FUNC:
        e->type = programfunc_e;
        break;
    case SymbolType::LIB_FUNC:
        e->type = libraryfunc_e;
        break;
    default:
        std::cerr << "Error: Invalid symbol type for lvalue_expr" << std::endl;
        delete e;
        return nullptr;
    }
    return e;
}
// Numeric constant
expr* newexpr_constnum(double n) {
    expr* e = newexpr(constnum_e);
    e->numConst = n;
    return e;
}

// Boolean constant
expr* newexpr_constbool(bool b) {
    expr* e = newexpr(constbool_e);
    e->boolConst = b;
    return e;
}

expr* make_bool(expr* e) {
    if (!e) return newexpr_constbool(false);
    
    // If it's already a boolean expression with lists, return as-is
    if (e->type == boolexpr_e && (e->truelist || e->falselist)) {
        return e;
    }
    
    // For ALL expressions (including constant booleans), create a boolean test
    expr* r = newexpr(boolexpr_e);
    r->truelist = newlist(nextquad());
    r->falselist = newlist(nextquad() + 1);
    
    // Always generate: if_eq e true (truelist)
    //                  jump (falselist)
    emit_jump(if_eq, e, newexpr_constbool(true), 0);  // Will be backpatched
    emit_jump(jump, nullptr, nullptr, 0);              // Will be backpatched
    
    return r;
}

expr* emit_relop(expr* left, expr* right, iopcode op) {
    expr* result = newexpr(boolexpr_e);
    
    // Initialize lists
    result->truelist = new quad_list();
    result->falselist = new quad_list();
    
    // Emit the comparison operation
    unsigned trueJump = nextquad();
    emit(op, left, right, nullptr);
    result->truelist->push_back(trueJump);
    
    // Emit the jump for the false case
    unsigned falseJump = nextquad();
    emit(jump, nullptr, nullptr, nullptr);
    result->falselist->push_back(falseJump);
    
    return result;
}

// String constant
expr* newexpr_conststring(const std::string& s) {
    expr* e = newexpr(conststring_e);
    e->strConst = s;
    return e;
}

// Temporary variable
// In quads.cpp
expr* newtemp() {
    std::ostringstream oss;
    oss << "_t" << tempCounter++;
    std::string name_str = oss.str();

    if (!symbolTable.insertLocalVar(name_str)) {
        std::cerr << "FATAL: Failed to insert temporary variable: " << name_str << " at line " << yylineno << std::endl;
        std::exit(1);
    }
    Symbol* sym_from_lookup = symbolTable.lookup(name_str, false, true);

    if (!sym_from_lookup) {
        std::cerr << "FATAL: Lookup for just-inserted temp '" << name_str << "' failed at line " << yylineno << "! Scope: " << symbolTable.getCurrentScopeLevel() << std::endl;
        // Optionally print current scope contents here for more debug info
        symbolTable.print(); // Temporary: print whole table to see
        std::exit(1);
    }
    if (sym_from_lookup->name != name_str) {
        std::cerr << "FATAL: Lookup for temp '" << name_str << "' returned symbol with different name: '" << sym_from_lookup->name << "'" << std::endl;
        std::exit(1);
    }

    // std::cerr << "DEBUG: newtemp created sym: " << sym_from_lookup->name << " at scope " << sym_from_lookup->scopeLevel << std::endl;

    expr* e = newexpr(var_e);
    e->sym = sym_from_lookup;
    return e;
}

// Reset the temporary variable counter
void resettemp() {
    tempCounter = 0;
}




// Make sure jump instructions use result for the target
void emit(iopcode op, expr* arg1, expr* arg2, expr* result) {
    quad q;
    q.op     = op;
    q.arg1   = arg1;
    q.arg2   = arg2;
    q.result = result;
    q.label  = currQuad;
    q.line   = yylineno;  // Make sure this is available
    q.taddress = 0;
    quads.push_back(q);
    currQuad++;
}


void emit_jump(iopcode op, expr* arg1, expr* arg2, unsigned target) {
    quad q;
    q.op = op;
    q.arg1 = arg1;
    q.arg2 = arg2;  
    q.result = nullptr;  // No result for jumps
    q.label = target;    // Target goes in label field
    q.line = yylineno;
    
    quads.push_back(q);
    currQuad++;
}

// If e is a tableitem, generate a TABLEGETELEM quad
expr* emit_iftableitem(expr* e) {
    if (!e || e->type != tableitem_e) return e;
    expr* temp = newtemp();
    emit(tablegetelem, e, e->index, temp);
    return temp;
}


expr* emit_bool(expr* e) {
    if (!e) return newexpr_constbool(false);

    // If it's already a concrete boolean or variable, return as-is
    if (e->type != boolexpr_e) {
        return e;
    }

    // If it's a boolexpr_e with lists, convert to concrete boolean value
    if (e->type == boolexpr_e && (e->truelist || e->falselist)) {
        expr* temp_result = newtemp();

        // Generate code to assign true/false based on the lists
        unsigned true_assign_label = nextquad();
        emit(assign, newexpr_constbool(true), nullptr, temp_result);
        
        unsigned jump_past_false_assign = nextquad();
        emit_jump(jump, nullptr, nullptr, 0); // Will be patched to skip false assignment
        
        unsigned false_assign_label = nextquad();
        emit(assign, newexpr_constbool(false), nullptr, temp_result);
        
        // Backpatch the lists
        if (e->truelist) {
            backpatch(e->truelist, true_assign_label);
            delete e->truelist;
            e->truelist = nullptr;
        }
        if (e->falselist) {
            backpatch(e->falselist, false_assign_label);
            delete e->falselist;
            e->falselist = nullptr;
        }
        
        // Patch the jump to skip false assignment
        patchlabel(jump_past_false_assign, nextquad());
        
        return temp_result;
    }

    // For other types, handle as before
    if (e->type == constnum_e) {
        return newexpr_constbool(e->numConst != 0.0);
    }
    if (e->type == conststring_e) {
        return newexpr_constbool(!e->strConst.empty());
    }
    if (e->type == nil_e) {
        return newexpr_constbool(false);
    }
    if (e->type == newtable_e || e->type == programfunc_e || e->type == libraryfunc_e) {
        return newexpr_constbool(true);
    }

    // Default case - treat as potentially boolean variable
    return e;
}

expr* ensure_bool_expr(expr* e) {
    if (!e) return make_bool(newexpr_constbool(false));
    
    // If already a boolean expression with lists, return as-is
    if (e->type == boolexpr_e && (e->truelist || e->falselist)) {
        return e;
    }
    
    // Convert to boolean expression with lists
    return make_bool(e);
}

quad_list* safe_merge(quad_list* list1, quad_list* list2) {
    if (!list1 && !list2) return nullptr;
    if (!list1) return list2 ? new quad_list(*list2) : nullptr;
    if (!list2) return new quad_list(*list1);
    
    quad_list* result = new quad_list(*list1);
    result->insert(result->end(), list2->begin(), list2->end());
    return result;
}

quad* getquad(unsigned index) {
    if (index < quads.size()) {
        return &quads[index];
    }
    return nullptr; // Or throw error
}

void clean_up_bool_expr(expr* e) {
    if (e && e->type == boolexpr_e) {
        delete e->truelist;
        delete e->falselist;
        e->truelist = nullptr;
        e->falselist = nullptr;
    }
}


static void printOperand(expr* e, std::ostream& out) {
    if (!e) {
        out << "";
        return;
    }
    
    switch (e->type) {
      case constnum_e:
        // For numeric constants, check if they're jump targets
        // and print them as-is
        if (floor(e->numConst) == e->numConst)
            out << static_cast<long>(e->numConst);
        else
            out << e->numConst;
        break;
        
      case constbool_e:
        out << (e->boolConst ? "true" : "false");
        break;
        
      case conststring_e:
        out << "\"" << e->strConst << "\"";  // Should produce "x", not ""x""
        break;
        
      case nil_e:
        out << "nil";
        break;
        
      default:
        if (e->sym)
            out << e->sym->name;
        else
            out << "";
    }
}



void printQuads() {
    std::ofstream out("quads.txt");
    if (!out.is_open()) {
        std::cerr << "Error: could not open quads.txt for writing\n";
        return;
    }

    const int W_QNUM   =  8;
    const int W_OPCODE = 16;
    const int W_RES    = 16;
    const int W_A1     = 16;
    const int W_A2     = 16;
    const int W_LABEL  = 12;

    // Header row
    out << std::left
        << std::setw(W_QNUM)   << "quad#"
        << std::setw(W_OPCODE) << "opcode"
        << std::setw(W_RES)    << "result"
        << std::setw(W_A1)     << "arg1"
        << std::setw(W_A2)     << "arg2"
        << std::setw(W_LABEL)  << "label"
        << "line\n";

    for (unsigned i = 0; i < currQuad; ++i) {
        auto& q = quads[i];

        out << std::left << std::setw(W_QNUM) << (std::to_string(i + 1) + ":")
        << std::setw(W_OPCODE) << iopcodeToString[q.op];

        std::ostringstream rs, a1s, a2s, ls;
        printOperand(q.arg1, a1s);
        printOperand(q.arg2, a2s);

        bool isJump =
            q.op == jump
         || q.op == if_eq   || q.op == if_noteq
         || q.op == if_less || q.op == if_lesseq
         || q.op == if_greater || q.op == if_greatereq;

        if (isJump) {
            // NEW: Check label field instead of result field
            ls << (q.label + 1);
            // Result field stays empty for jumps
        } else {
            // Normal operations use result field
            printOperand(q.result, rs);
        }

        out 
          << std::setw(W_RES)   << rs.str()
          << std::setw(W_A1)    << a1s.str()
          << std::setw(W_A2)    << a2s.str()
          << std::setw(W_LABEL) << ls.str()
          << "line " << q.line
          << "\n";
    }

    out.close();
}


