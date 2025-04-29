#ifndef QUADS_H
#define QUADS_H

#include <string>
#include <vector>
#include "symTable.h"


typedef std::vector<unsigned> quad_list;
extern const char* iopcodeToString[];

enum iopcode {
    assign, add, sub, mul, divi, mod, uminus,
    and_, or_, not_,
    if_eq, if_noteq, if_lesseq, if_greatereq, if_less, if_greater,
    jump,
    call, param, ret, getretval,
    funcstart, funcend,
    tablecreate, tablegetelem, tablesetelem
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
};

struct quad {
    iopcode op;
    expr* result;
    expr* arg1;
    expr* arg2;
    unsigned label;
    unsigned line;
};

expr* newexpr(expr_t type);
expr* newexpr_constnum(double n);
expr* newexpr_constbool(bool b);
expr* newexpr_conststring(const std::string& s);
expr* newtemp();
// Create a new list containing only the given quad index
quad_list newlist(unsigned quad);

// Merge two lists into a new list
quad_list merge(const quad_list& list1, const quad_list& list2);

// Set the result field (label) of all quads in the list to the given label
void backpatch(const quad_list& list, unsigned label);

// Print a list (for debugging)
void printList(const quad_list& list);

void emit(iopcode op, expr* arg1, expr* arg2, expr* result);
expr* emit_iftableitem(expr* e);

void printQuads();

#endif // QUADS_H