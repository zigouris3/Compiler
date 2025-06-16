#ifndef QUADS_H
#define QUADS_H

#include <string>
#include <vector>
#include "symTable.h"
#include <cassert>
#include <string.h>
#include <iostream>



extern unsigned currQuad;
extern const char* iopcodeToString[];

enum iopcode {
    assign, add, sub,
    mul, divi, mod,
    uminus, and_, or_,
    not_, if_eq, if_noteq,
    if_less,        
    if_lesseq,      
    if_greater,     
    if_greatereq,   
    jump, call,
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
    unsigned taddress;
};

struct ForPrefixInfo {
    unsigned        cond_start_label; // M marker
    quad_list*      true_list;        // cond‐true backpatch list
    quad_list*      false_list;       // cond‐false backpatch list
};

expr* lvalue_expr(Symbol* sym);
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


void emit(iopcode op, expr* arg1, expr* arg2, expr* result);
expr* emit_iftableitem(expr* e);
expr* emit_bool(expr* e);
expr* make_bool(expr* e);
void printQuads();
expr* emit_relop(expr* e1, expr* e2, iopcode op);
inline bool isTemp(expr* e) {
  return e && e->sym && e->sym->name.rfind("_t",0)==0;
}
void emit_jump(iopcode op, expr* arg1, expr* arg2, unsigned target);
inline expr* flattenTableChain(expr* e) {
    expr* cur = e;
    // As long as we’re looking at a “table lookup” AST node...
    while (cur->type == tableitem_e) {
        // emit TABLEGETELEM cur.index into a fresh temp
        cur = emit_iftableitem(cur);
    }
    return cur;
}
quad_list* safe_merge(quad_list* list1, quad_list* list2);

expr* ensure_bool_expr(expr* e);
void clean_up_bool_expr(expr* e);

void check_arith(expr* e, const char* op);
inline expr* make_func_expr(Symbol* f)
{
    expr* e  = newexpr(programfunc_e);   // or libraryfunc_e for libs
    e->sym   = f;
    return e;
}
// Add to quads.h or quads.cpp
quad* getquad(unsigned index);




#endif