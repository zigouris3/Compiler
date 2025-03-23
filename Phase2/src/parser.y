%{
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include "al.h"  // Include your token definitions and headers

void yyerror(const char *s);
extern int yylex();
extern int yyparse();
extern FILE *yyin;
%}

%union {
    char* str;
    int intval;
    float floatval;
}

%token <str>    IDENTIFIER STRING
%token <intval>  INTEGER
%token <floatval> FLOAT
%token          IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token          ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE
%token          LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD

%start program
%%

program       : stmt_list                           { std::cout << "program -> stmt_list" << std::endl; };

stmt_list     : stmt stmt_list
             | /* empty */;

stmt          : expr SEMI                           { std::cout << "stmt -> expr;" << std::endl; }
             | ifstmt
             | whilestmt
             | forstmt
             | returnstmt
             | BREAK SEMI                          { std::cout << "stmt -> break;" << std::endl; }
             | CONTINUE SEMI                       { std::cout << "stmt -> continue;" << std::endl; }
             | block
             | funcdef
             | SEMI;

expr          : assignexpr
             | expr op expr
             | term;

op            : PLUS | MINUS | MULTI | DIV | MOD | GT | GTE | LT | LTE | EQUAL | NEQUAL | AND | OR;

term          : LP expr RP
             | MINUS expr
             | NOT expr
             | INC lvalue
             | lvalue INC
             | DEC lvalue
             | lvalue DEC
             | primary;

assignexpr    : lvalue ASSIGN expr;

primary       : lvalue
             | call
             | objectdef
             | LP funcdef RP
             | const;

lvalue        : IDENTIFIER
             | LOCAL IDENTIFIER
             | NS IDENTIFIER
             | member;

member        : lvalue DOT IDENTIFIER
             | lvalue LB expr RB
             | call DOT IDENTIFIER
             | call LB expr RB;

call          : call LP elist RP
             | lvalue callsuffix
             | LP funcdef RP LP elist RP;

callsuffix    : normcall
             | methodcall;

normcall      : LP elist RP;

methodcall    : DD IDENTIFIER LP elist RP;

elist         : /* empty */
             | expr
             | expr COMMA elist;

objectdef     : LB elist RB
             | LB indexed RB;

indexed       : indexedelem
             | indexedelem COMMA indexed;

indexedelem   : LAB expr COLON expr RAB;

block         : LAB stmt_list RAB;

funcdef       : FUNCTION IDENTIFIER LP idlist RP block
             | FUNCTION LP idlist RP block;

const         : INTEGER
             | FLOAT
             | STRING
             | NIL
             | TRUE
             | FALSE;

idlist        : /* empty */
             | IDENTIFIER
             | IDENTIFIER COMMA idlist;

ifstmt        : IF LP expr RP stmt ELSE stmt
             | IF LP expr RP stmt;

whilestmt     : WHILE LP expr RP stmt;

forstmt       : FOR LP elist SEMI expr SEMI elist RP stmt;

returnstmt    : RETURN expr SEMI
             | RETURN SEMI;

%%

void yyerror(const char *s) {
    std::cerr << "Error: " << s << std::endl;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            std::cerr << "Cannot open file: " << argv[1] << std::endl;
            return 1;
        }
    } else {
        yyin = stdin;
    }
    return yyparse();
}
