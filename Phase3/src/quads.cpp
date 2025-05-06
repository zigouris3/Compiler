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

// Create a fresh expression node
expr* newexpr(expr_t type) {
    expr* e = new expr();
    e->type     = type;
    e->sym      = nullptr;
    e->index    = nullptr;
    e->numConst = 0.0;
    e->boolConst= false;
    e->strConst.clear();
    // Initialize the backpatching lists
    e->truelist = new quad_list();
    e->falselist = new quad_list();
    e->nextlist = new quad_list();
    e->breaklist = new quad_list();
    e->continuelist = new quad_list();
    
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

// Merge two lists
quad_list* merge(quad_list* list1, quad_list* list2) {
    if (!list1) return list2;
    if (!list2) return list1;
    
    quad_list* result = new quad_list(*list1);
    result->insert(result->end(), list2->begin(), list2->end());
    return result;
}

void backpatch(quad_list* list, unsigned label) {
    if (!list) return;
    
    for (unsigned quad_idx : *list) {
        if (quad_idx < quads.size()) {
            // For jump instructions, set the result to a numeric constant with the destination
            quads[quad_idx].result = newexpr_constnum(label);
        }
    }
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
    // If it’s already back-patchable, keep it.
    if (e->type == boolexpr_e) return e;

    // Otherwise, build a boolexpr_e with real jumps.
    expr* b = newexpr(boolexpr_e);

    // “if e == true goto ___”
    b->truelist = newlist(nextquad());
    emit(if_eq, e, newexpr_constbool(true), nullptr);

    // “else jump ___”
    b->falselist = newlist(nextquad());
    emit(jump, nullptr, nullptr, nullptr);

    return b;
}

// String constant
expr* newexpr_conststring(const std::string& s) {
    expr* e = newexpr(conststring_e);
    e->strConst = s;
    return e;
}

// Temporary variable
expr* newtemp() {
    std::ostringstream oss;
    oss << "_t" << tempCounter++;
    std::string name = oss.str();

    if (!symbolTable.insertLocalVar(name)) {
        std::cerr << "Failed to insert temporary variable: " << name << std::endl;
        std::exit(1);
    }
    Symbol* sym = symbolTable.lookup(name, false, true);
    expr* e = newexpr(var_e);
    e->sym = sym;
    return e;
}

// Emit a quad
void emit(iopcode op, expr* arg1, expr* arg2, expr* result) {
    quad q;
    q.op     = op;
    q.arg1   = arg1;
    q.arg2   = arg2;
    q.result = result;
    q.label  = currQuad;
    q.line   = yylineno;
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
    // 1) make a temp to hold the boolean
    expr* temp = newtemp();

    // 2) patch every “true” branch to right _before_ the true‐assign
    backpatch(e->truelist, nextquad());

    // 3) emit the “true” assignment
    emit(assign, newexpr_constbool(true), nullptr, temp);

    // 4) emit a jump that will skip over the false‐assign, remember its index
    unsigned skipFalse = nextquad();
    emit(jump, nullptr, nullptr, nullptr);

    // 5) patch every “false” branch to land _right here_
    backpatch(e->falselist, nextquad());

    // 6) emit the “false” assignment
    emit(assign, newexpr_constbool(false), nullptr, temp);

    // 7) now fix that skip‐jump so it jumps to _after_ the false‐assign
    quad_list* l = newlist(skipFalse);
    backpatch(l, nextquad());

    return temp;
}

// Print a list (for debugging)
void printList(const quad_list& list) {
    std::cout << "List: ";
    for (unsigned quad_idx : list) {
        std::cout << quad_idx << " ";
    }
    std::cout << std::endl;
}


// Print one operand (handles constants & variables)
static void printOperand(expr* e, std::ostream& out) {
    if (!e) {
        out << "_";
        return;
    }
    switch (e->type) {
      case constnum_e:
        // integer vs float formatting
        if (floor(e->numConst) == e->numConst)
            out << static_cast<long>(e->numConst);
        else
            out << e->numConst;
        break;

      case constbool_e:
        out << std::boolalpha << e->boolConst << std::noboolalpha;
        break;

      case conststring_e:
        out << '"' << e->strConst << '"';
        break;

      case nil_e:
        out << "nil";
        break;

      default:
        if (e->sym)
            out << e->sym->name;
        else
            out << "_";
    }
}

void printQuads() {
    std::ofstream out("quads.txt");
    out << std::left << std::setw(5) << "NO." << std::setw(16) << "OPCODE" << std::setw(12)
        << "RESULT" << std::setw(12) << "ARG1" << std::setw(12) << "ARG2" << "LABEL" << std::endl;

    for (unsigned i = 0; i < currQuad; ++i) {
        auto &q = quads[i];
        out << "#" << std::left << std::setw(4) << i + 1
            << std::setw(16) << iopcodeToString[q.op];

        std::ostringstream result, arg1, arg2;
        printOperand(q.result, result);
        printOperand(q.arg1, arg1);
        printOperand(q.arg2, arg2);

        out << std::setw(12) << result.str()
            << std::setw(12) << arg1.str()
            << std::setw(12) << arg2.str()
            << "[line " << q.line << "]" << std::endl;
    }
}