#ifndef QUADS_H
#define QUADS_H

#include <string>
#include <vector>
#include "symTable.h"
#include <cassert>

// Define quad_list as a vector of unsigned integers
typedef std::vector<unsigned> quad_list;
extern unsigned currQuad;
extern const char* iopcodeToString[];

enum iopcode {
    assign, add, sub,
    mul, divi, mod,
    uminus, and_, or_,
    not_, if_eq, if_noteq, 
    if_lesseq, if_greatereq, if_less, 
    if_greater, jump, call,
    param, ret, getretval,
    funcstart, funcend, tablecreate, 
    tablegetelem, tablesetelem
};

enum expr_t {
    var_e, tableitem_e, programfunc_e, libraryfunc_e,
    arithexpr_e, boolexpr_e, assignexpr_e,
    newtable_e, constnum_e, constbool_e, conststring_e,
    nil_e
};

struct expr {
    expr_t type;
    Symbol* sym;
    expr* index; // For table item (tablesetelem/getelem)
    double numConst;
    std::string strConst;
    bool boolConst;
    // For backpatching
    quad_list* truelist;
    quad_list* falselist;
    quad_list* nextlist;
    quad_list* breaklist;
    quad_list* continuelist;
};

struct quad {
    iopcode op;
    expr* result;
    expr* arg1;
    expr* arg2;
    unsigned label;
    unsigned line;
};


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
expr* newexpr(expr_t type);
expr* newexpr_constnum(double n);
expr* newexpr_constbool(bool b);
expr* newexpr_conststring(const std::string& s);
expr* newtemp();
void resettemp();

// Create a new list containing only the given quad index
quad_list* newlist(unsigned quad);

// Merge two lists into a new list
quad_list* merge(quad_list* list1, quad_list* list2);

// Set the result field (label) of all quads in the list to the given label
void backpatch(quad_list* list, unsigned label);
void patchlabel(unsigned quad, unsigned label);
unsigned nextquad();

// Print a list (for debugging)
void printList(quad_list* list);

void emit(iopcode op, expr* arg1, expr* arg2, expr* result);
expr* emit_iftableitem(expr* e);
expr* emit_bool(expr* e);
expr* make_bool(expr* e);
void printJumpQuads();
void printQuads();
void testBackpatching();
#endif