%{
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include "symtable.h"
#include "semantics.h"

extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex();
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
SymbolTable symbolTable;
%}

%union {
    char* str;
    int intval;
    float floatval;
    Symbol* sym;
}

%token <str> IDENTIFIER STRING
%token <intval> INTEGER
%token <floatval> FLOAT
%token IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE
%token LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD

%type <sym> lvalue
%type <sym> funcdef

/* Define operator precedence */
%left OR
%left AND
%nonassoc EQUAL NEQUAL
%nonassoc GT GTE LT LTE
%left PLUS MINUS
%left MULTI DIV MOD
%right NOT
%left DOT
%right ASSIGN
%nonassoc INC DEC
%nonassoc UMINUS

%start program

%%

program       : stmt_list                           
              { 
                  std::cout << "program -> stmt_list" << std::endl;
                  
                  // At the end of parsing, print the symbol table
                  symbolTable.print();
              }
              ;

stmt_list     : stmt stmt_list              
              | /* empty */
              ;

stmt          : expr SEMI                           
              { 
                  std::cout << "stmt -> expr;" << std::endl; 
              }
              | ifstmt
              | whilestmt
              | forstmt
              | returnstmt
              | BREAK SEMI                          
              { 
                  std::cout << "stmt -> break;" << std::endl; 
              }
              | CONTINUE SEMI                       
              { 
                  std::cout << "stmt -> continue;" << std::endl; 
              }
              | block
              | funcdef SEMI
              {
                  std::cout << "stmt -> funcdef;" << std::endl;
              }
              | SEMI
              {
                  std::cout << "stmt -> ;" << std::endl;
              }
              ;

whilestmt     : WHILE LP expr RP stmt
              {
                  std::cout << "whilestmt -> while (expr) stmt" << std::endl;
              }
              ;

forstmt       : FOR LP elist SEMI expr SEMI elist RP stmt
              {
                  std::cout << "forstmt -> for (elist; expr; elist) stmt" << std::endl;
              }
              ;

returnstmt    : RETURN expr SEMI
              {
                  std::cout << "returnstmt -> return expr;" << std::endl;
              }
              | RETURN SEMI
              {
                  std::cout << "returnstmt -> return;" << std::endl;
              }
              ;

expr          : assignexpr
              | expr PLUS expr
              | expr MINUS expr
              | expr MULTI expr
              | expr DIV expr
              | expr MOD expr
              | expr GT expr
              | expr GTE expr
              | expr LT expr
              | expr LTE expr
              | expr EQUAL expr
              | expr NEQUAL expr
              | expr AND expr
              | expr OR expr
              | term
              ;

term          : LP expr RP
              | MINUS expr %prec UMINUS
              | NOT expr
              | INC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
              }
              | lvalue INC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
              }
              | DEC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
              }
              | lvalue DEC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
              }
              | primary
              ;

assignexpr    : lvalue ASSIGN expr
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
              }
              ;

primary       : lvalue
              | call
              | objectdef
              | LP funcdef RP
              | const
              ;

lvalue        : IDENTIFIER
              {
                  // Plain identifier reference
                  Symbol* sym = handlePlainIdentifier(symbolTable, $1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
                  std::cout << "lvalue -> " << $1 << std::endl;
              }
              | LOCAL IDENTIFIER
              {
                  // Local identifier reference
                  Symbol* sym = handleLocalIdentifier(symbolTable, $2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
                  std::cout << "lvalue -> local " << $2 << std::endl;
              }
              | NS IDENTIFIER
              {
                  // Global identifier reference
                  Symbol* sym = handleGlobalIdentifier(symbolTable, $2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
                  std::cout << "lvalue -> :: " << $2 << std::endl;
              }
              | member
              ;

/* Example of member handling - would need to be expanded */
member        : lvalue DOT IDENTIFIER { std::cout << "member -> lvalue . id" << std::endl; }
              | lvalue LB expr RB { std::cout << "member -> lvalue [ expr ]" << std::endl; }
              | call DOT IDENTIFIER { std::cout << "member -> call . id" << std::endl; }
              | call LB expr RB { std::cout << "member -> call [ expr ]" << std::endl; }
              ;

/* Call handling */
call          : call LP elist RP
              {
                  // Check if the call expression is a function
                  // This would require additional semantic handling
                  std::cout << "call -> call (elist)" << std::endl;
              }
              | lvalue callsuffix
              {
                  // Check if lvalue is callable
                  if (!checkCallable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "call -> lvalue callsuffix" << std::endl;
              }
              | LP funcdef RP LP elist RP
              {
                  // Anonymous function call
                  std::cout << "call -> (funcdef) (elist)" << std::endl;
              }
              ;

callsuffix    : normcall
              | methodcall
              ;

normcall      : LP elist RP
              {
                  std::cout << "normcall -> (elist)" << std::endl;
              }
              ;

methodcall    : DD IDENTIFIER LP elist RP
              {
                  std::cout << "methodcall -> .. " << $2 << " (elist)" << std::endl;
              }
              ;

elist         : /* empty */
              {
                  std::cout << "elist -> empty" << std::endl;
              }
              | expr
              {
                  std::cout << "elist -> expr" << std::endl;
              }
              | expr COMMA elist
              {
                  std::cout << "elist -> expr, elist" << std::endl;
              }
              ;

/* Object definition handling */
objectdef     : LB elist RB
              {
                  std::cout << "objectdef -> [ elist ]" << std::endl;
              }
              | LB indexed RB
              {
                  std::cout << "objectdef -> [ indexed ]" << std::endl;
              }
              ;

indexed       : indexedelem
              {
                  std::cout << "indexed -> indexedelem" << std::endl;
              }
              | indexedelem COMMA indexed
              {
                  std::cout << "indexed -> indexedelem, indexed" << std::endl;
              }
              ;

indexedelem   : LAB expr COLON expr RAB
              {
                  std::cout << "indexedelem -> { expr : expr }" << std::endl;
              }
              ;

block         : LAB
              {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
              }
              stmt_list RAB
              {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                  std::cout << "block -> { stmt_list }" << std::endl;
              }
              ;

funcdef       : FUNCTION IDENTIFIER
              {
                  // Handle function definition start
                  Symbol* sym = handleFunctionDefinition(symbolTable, $2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $<sym>$ = sym;  // Save function symbol for later
              }
              LP idlist RP
              block
              {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  $$ = $<sym>3;  // Use the saved function symbol
                  std::cout << "funcdef -> function " << $2 << " (idlist) block" << std::endl;
              }
              | FUNCTION
              {
                  // Generate a unique name for anonymous function
                  static int anonymousFuncCounter = 0;
                  char uniqueName[32];
                  sprintf(uniqueName, "$_f%d", anonymousFuncCounter++);
                  
                  // Handle anonymous function definition
                  Symbol* sym = handleFunctionDefinition(symbolTable, uniqueName, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $<sym>$ = sym;  // Save function symbol for later
              }
              LP idlist RP
              block
              {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  $$ = $<sym>2;  // Use the saved function symbol
                  std::cout << "funcdef -> function (idlist) block" << std::endl;
              }
              ;

idlist        : /* empty */
              {
                  std::cout << "idlist -> empty" << std::endl;
              }
              | IDENTIFIER
              {
                  // First formal parameter
                  Symbol* sym = handleFormalParameter(symbolTable, $1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << $1 << std::endl;
              }
              | IDENTIFIER COMMA idlist
              {
                  // Formal parameter followed by more parameters
                  Symbol* sym = handleFormalParameter(symbolTable, $1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << $1 << ", idlist" << std::endl;
              }
              ;

const         : INTEGER { std::cout << "const -> " << $1 << std::endl; }
              | FLOAT { std::cout << "const -> " << $1 << std::endl; }
              | STRING { std::cout << "const -> " << $1 << std::endl; }
              | NIL { std::cout << "const -> nil" << std::endl; }
              | TRUE { std::cout << "const -> true" << std::endl; }
              | FALSE { std::cout << "const -> false" << std::endl; }
              ;

ifstmt        : IF LP expr RP stmt ELSE stmt
              {
                  std::cout << "ifstmt -> if (expr) stmt else stmt" << std::endl;
              }
              | IF LP expr RP stmt %prec UMINUS
              {
                  std::cout << "ifstmt -> if (expr) stmt" << std::endl;
              }