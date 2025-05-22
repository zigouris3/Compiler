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

expr* ensureTemp(expr* e) {
  if (isTemp(e)) return e;
  expr* tmp = newtemp();
  emit(assign, e, nullptr, tmp);
  return tmp;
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

void init_stmt_lists(expr* e) {
    if (!e) return;
    if (!e->breaklist) e->breaklist = nullptr;
    if (!e->continuelist) e->continuelist = nullptr;
}

quad_list* merge(quad_list* list1, quad_list* list2) {

    

    // Your existing merge logic (which handles nulls correctly)
    if (!list1) {
        if (!list2) return new quad_list();
        return new quad_list(*list2);
    }
    if (!list2) {
        return new quad_list(*list1);
    }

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
  expr* r = newexpr(boolexpr_e);
  r->truelist  = new quad_list();
  r->falselist = new quad_list();

  unsigned t = nextquad();
  emit(if_eq, e, newexpr_constbool(true), nullptr);
  r->truelist->push_back(t);

  unsigned f = nextquad();
  emit(jump, nullptr, nullptr, nullptr);
  r->falselist->push_back(f);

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


// In quads.cpp
expr* emit_bool(expr* e) {
    if (!e) return newexpr_constbool(false); // Or handle error

    // If e is already a concrete boolean value or a variable likely holding one.
    if (e->type == constbool_e) return e;
    if (e->type == var_e || e->type == arithexpr_e || e->type == assignexpr_e) {
        // We assume these types, if used in a boolean context, already hold a
        // value that can be interpreted as bool (e.g. 0 vs non-0 for numbers,
        // or already a boolean if it's a temp from a previous bool op).
        // A stricter type system might require explicit conversion here.
        // For Alpha's dynamic typing, often just using it is okay.
        // If it MUST be a true/false, you might need a new temp and assign based on (e != 0) or similar.
        // For simplicity, let's assume if it's var_e here, it's intended as a boolean.
        // If it came from a full-eval AND/OR/NOT, it IS a var_e holding true/false.
        return e;
    }

    // If e is a boolexpr_e with true/false lists (from relational ops or short-circuit AND/OR)
    if (e->type == boolexpr_e && (e->truelist || e->falselist)) {
        expr* temp_result = newtemp(); // This will be var_e

        // if e->truelist is null, it means the expression can never be true via this path
        // or it's an unconditional true (e.g. from `true` literal processed by make_bool).
        // Similar logic for falselist.

        unsigned true_assign_label = nextquad();
        emit(assign, nullptr, nullptr, temp_result); // temp_result = true
        getquad(currQuad-1)->arg1 = newexpr_constbool(true); // Set the source for assign

        unsigned jump_past_false_assign_quad = nextquad();
        emit(jump, nullptr, nullptr, nullptr); // Jump over the false assignment

        unsigned false_assign_label = nextquad();
        emit(assign, nullptr, nullptr, temp_result); // temp_result = false
        getquad(currQuad-1)->arg1 = newexpr_constbool(false);

        backpatch(e->truelist, true_assign_label);
        backpatch(e->falselist, false_assign_label);
        patchlabel(jump_past_false_assign_quad, nextquad()); // Target is after false assignment

        // Clean up the lists from 'e' as they've been used
        delete e->truelist; e->truelist = nullptr;
        delete e->falselist; e->falselist = nullptr;
        if(e->sym == nullptr && e->index == nullptr /* and other fields are default for a pure boolexpr_e placeholder */ ) {
            // If 'e' was just a temporary expr to hold lists, it can be freed.
            // Be careful not to free 'e' if it's a more complex expr that happens to be boolexpr_e
            // free_expr(e); // Conditional free
        }


        return temp_result;
    }

    // Default: for other types like constnum_e, treat non-zero as true, zero as false
    // This is how Alpha often behaves.
    if (e->type == constnum_e) {
        return newexpr_constbool(e->numConst != 0.0);
    }
    if (e->type == conststring_e) { // Non-empty string is true
        return newexpr_constbool(!e->strConst.empty());
    }
    if (e->type == nil_e) {
        return newexpr_constbool(false);
    }
    // if it's newtable_e, programfunc_e, libraryfunc_e, they are usually "true"
    if (e->type == newtable_e || e->type == programfunc_e || e->type == libraryfunc_e) {
        return newexpr_constbool(true);
    }


    // Fallback: if type is not handled above, create a default false or error
    // For now, let's make a new temp and assume it needs to be compared to true (like make_bool)
    // This path should ideally not be hit if all cases are handled.
    std::cerr << "Warning: emit_bool encountered unhandled expr type: " << e->type << std::endl;
    expr* temp_fallback = newtemp();
    emit(if_eq, e, newexpr_constbool(true), newexpr_constnum(nextquad()+3) );
    emit(assign, newexpr_constbool(false), nullptr, temp_fallback);
    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad()+2));
    emit(assign, newexpr_constbool(true), nullptr, temp_fallback);
    return temp_fallback;
}
quad* getquad(unsigned index) {
    if (index < quads.size()) {
        return &quads[index];
    }
    return nullptr; // Or throw error
}

// Print a list (for debugging)
void printList(quad_list* list) {
    if (!list) {
        std::cout << "null list" << std::endl;
        return;
    }
    
    std::cout << "List: ";
    for (unsigned quad_idx : *list) {
        std::cout << quad_idx << " ";
    }
    std::cout << std::endl;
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
            if (q.label != 0) {  // Assuming 0 means unpatched
                ls << (q.label + 1);
            }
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



// Add this to your quads.cpp file
void free_expr(expr* e) {
    if (!e) return;
    
    // Free the lists
    delete e->truelist;
    delete e->falselist;
    delete e->nextlist;
    delete e->breaklist;
    delete e->continuelist;
    
    // Don't delete e->sym or e->index as they might be shared
    
    delete e;
}

// Call this when done with an expression