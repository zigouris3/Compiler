#ifndef QUADS_H
#define QUADS_H

#include <string>
#include <vector>
#include "symTable.h"
#include <cassert>
#include <string.h>
#include <iostream>

// Define quad_list as a vector of unsigned integers

extern unsigned currQuad;
extern const char* iopcodeToString[];

enum iopcode {
    assign, add, sub,
    mul, divi, mod, // Assuming 'div' in string array should be 'divi' here or vice-versa
    uminus, and_, or_,
    not_, if_eq, if_noteq,
    // Corrected order to match your string array
    if_less,        // Now at index 12
    if_lesseq,      // Now at index 13
    if_greater,     // Now at index 14
    if_greatereq,   // Now at index 15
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

// Print a list (for debugging)
void printList(quad_list* list);

void emit(iopcode op, expr* arg1, expr* arg2, expr* result);
expr* emit_iftableitem(expr* e);
expr* emit_bool(expr* e);
expr* make_bool(expr* e);
void printQuads();
expr* emit_relop(expr* e1, expr* e2, iopcode op);
void free_expr(expr* e);
void init_stmt_lists(expr* e);
inline bool isTemp(expr* e) {
  return e && e->sym && e->sym->name.rfind("_t",0)==0;
}
expr* ensureTemp(expr* e);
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
inline expr* member_item(expr* lv, const std::string& name) {
  /* 1) if lv is already a table lookup, fetch its current value */
  lv = emit_iftableitem(lv);
  /* 2) package it up as a new tableitem_e with the string index */
  expr* ti = newexpr(tableitem_e);
  ti->sym   = lv->sym;
  ti->index = newexpr_conststring(name);
  return ti;
}

inline void print_quad_list_with_addr_for_debug(const std::string& label, quad_list* list) {
    std::cout << label;
    if (!list) {
        std::cout << "null (list addr: nullptr)" << std::endl;
        return;
    }
    std::cout << "(size " << list->size() << ", list addr: " << static_cast<void*>(list) << "): ";
    for (unsigned int q_idx : *list) {
        std::cout << q_idx << " ";
    }
    std::cout << std::endl;
}
inline void print_quad_list_for_debug(const std::string& label, quad_list* list) {
    std::cout << label;
    if (!list) {
        std::cout << "null" << std::endl;
        return;
    }
    std::cout << "(size " << list->size() << "): ";
    for (unsigned int q_idx : *list) {
        std::cout << q_idx << " ";
    }
    std::cout << std::endl;
}

void check_arith(expr* e, const char* op);

// Add to quads.h or quads.cpp
quad* getquad(unsigned index);

#endif