%{
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include "al.h"  // Include your token definitions and headers

void yyerror(const char *s);
extern int yylex();
extern int yyparse();
extern char *yytext;
extern FILE *yyin;
%}

%define parse.error verbose
%start program
%union {
    char* str;
    int intval;
    float floatval;
}

%token <str>    IDENTIFIER STRING
%token <intval>  INTEGER
%token <floatval> FLOAT
%token <str>     IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token          ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE PLUSEQ MINEQ MULTEQ DIVEQ
%token          LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD

//Define bottom-up and left-to-right operator precedence
%right ASSIGN              // Assignment has right-to-left associativity, high precedence
%left OR                   // OR has left-to-right associativity, lower precedence than AND
%left AND                  // AND has left-to-right associativity
%nonassoc EQUAL NEQUAL     // Equal/Not equal comparisons are non-associative
%nonassoc GT GTE LT LTE    // Relational comparisons
%nonassoc LOWER_THAN_ELSE  // Special precedence for handling ELSE in conditionals
%nonassoc ELSE             // Handle else precedence carefully
%left PLUS MINUS           // Addition and subtraction have left-to-right associativity
%left MULTI DIV MOD        // Multiplication, division, and modulus have left-to-right associativity
%right NOT INC DEC UMINUS  // These are right-associative and usually unary operators
%left DOT DD               // Dot and double dot are typically used for member accesses or ranges
%left LB RB                // Brackets usually for array indexing or list definitions
%left LP RP                // Parentheses for grouping expressions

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

op            : PLUS | MINUS | MULTI | DIV | MOD | GT | GTE | LT | LTE | EQUAL | NEQUAL | AND | OR | PLUSEQ | MINEQ | MULTEQ | DIVEQ;

term          : LP expr RP
             | MINUS expr
             | NOT expr
             | INC lvalue
             | lvalue INC
             | DEC lvalue
             | lvalue DEC
             | primary;

assignexpr    : lvalue ASSIGN expr
             | lvalue PLUSEQ expr
             | lvalue MINEQ expr
             | lvalue MULTEQ expr
             | lvalue DIVEQ expr;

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
    yyparse();
    return 0;
}
