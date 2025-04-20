#include "quads.h"
#include <iostream>
#include <fstream>
#include <sstream>

std::vector<quad> quads;
unsigned currQuad = 0;
unsigned tempCounter = 0;

expr* newexpr(expr_t type) {
    expr* e = new expr();
    e->type = type;
    e->sym = nullptr;
    e->index = nullptr;
    e->numConst = 0;
    e->boolConst = false;
    return e;
}

expr* newexpr_constnum(double n) {
    expr* e = newexpr(constnum_e);
    e->numConst = n;
    return e;
}

expr* newexpr_constbool(bool b) {
    expr* e = newexpr(constbool_e);
    e->boolConst = b;
    return e;
}

expr* newexpr_conststring(const std::string& s) {
    expr* e = newexpr(conststring_e);
    e->strConst = s;
    return e;
}

expr* newtemp() {
    std::ostringstream oss;
    oss << "_t" << tempCounter++;
    std::string name = oss.str();
    // Assume we insert temp symbol at current scope
    Symbol* sym = new Symbol(name, SymbolType::LOCAL_VAR, 0, 0); // dummy values, update later
    expr* e = newexpr(var_e);
    e->sym = sym;
    return e;
}

void emit(iopcode op, expr* arg1, expr* arg2, expr* result) {
    quad q;
    q.op = op;
    q.arg1 = arg1;
    q.arg2 = arg2;
    q.result = result;
    q.label = currQuad;
    q.line = 0; // update from parser
    quads.push_back(q);
    currQuad++;
}

void printQuads() {
    std::ofstream out("quads.txt");
    for (const quad& q : quads) {
        out << q.label << ": " << q.op << " ";
        if (q.arg1 && q.arg1->sym) out << q.arg1->sym->name << " ";
        else out << "_ ";

        if (q.arg2 && q.arg2->sym) out << q.arg2->sym->name << " ";
        else out << "_ ";

        if (q.result && q.result->sym) out << q.result->sym->name;
        else out << "_";

        out << "\n";
    }
}
