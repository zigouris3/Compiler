%{
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"
#include "context_tracker.h"


extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex(void);
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
SymbolTable symbolTable;
ContextTracker contextTracker;
%}

%union {
    std::string* str;
    int intval;
    float floatval;
    struct Symbol* sym;
}

%token <str> IDENTIFIER STRING COMMENT BLOCK_COMMENT SINGLE_LINE_COMMENT KEYWORD OPERATOR PUNCT_MARK NESTED_COMMENT UNKNOWN
%token <intval> INTEGER
%token <floatval> FLOAT
%token IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE
%token LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD

%type <sym> lvalue
%type <sym> funcdef
%type <sym> member
%type <sym> call
%type <sym> primary
%type <sym> expr
%type <sym> term
%type <sym> assignexpr

/* Define operator precedence (highest to lowest) as specified in PDF */
%right ASSIGN 
%left OR
%left AND
%nonassoc EQUAL NEQUAL
%nonassoc GT GTE LT LTE
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE
%left PLUS MINUS
%left MULTI DIV MOD 
%right NOT INC DEC UMINUS 
%left DOT DD
%left LB RB
%left LP RP 

%start program

%%

program       : stmt_list
              {
                  // At the end of parsing, print the symbol table
                  symbolTable.print();
              }
              ;


stmt_list     : stmt stmt_list
              {
              }
              | /* empty */
              {
              }
              ;

stmt          : expr SEMI
              {
              }
              | ifstmt
              | whilestmt
              | forstmt
              | returnstmt
              | BREAK SEMI
              {
                  // Check if break is used inside a loop
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
              }
              | CONTINUE SEMI
              {
                  // Check if continue is used inside a loop
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
              }
              | block
              | funcdef
              {
                  // Function definition itself is a valid statement (no semicolon needed)
              }
              | SEMI
              {
              }
              ;
expr          : assignexpr
              {
                  $$ = $1;
              }
              | expr PLUS expr
              {
                  $$ = nullptr;
              }
              | expr MINUS expr
              {
                  $$ = nullptr;
              }
              | expr MULTI expr
              {
                  $$ = nullptr;
              }
              | expr DIV expr
              {
                  $$ = nullptr;
              }
              | expr MOD expr
              {
                  $$ = nullptr;
              }
              | expr GT expr
              {
                  $$ = nullptr;
              }
              | expr GTE expr
              {
                  $$ = nullptr;
              }
              | expr LT expr
              {
                  $$ = nullptr;
              }
              | expr LTE expr
              {
                  $$ = nullptr;
              }
              | expr EQUAL expr
              {
                  $$ = nullptr;
              }
              | expr NEQUAL expr
              {
                  $$ = nullptr;
              }
              | expr AND expr
              {
                  $$ = nullptr;
              }
              | expr OR expr
              {
                  $$ = nullptr;
              }
              | term
              {
                  $$ = $1;
              }
              ;

term          : LP expr RP
              {
                  $$ = $2;
              }
              | MINUS expr %prec UMINUS
              {
                  $$ = nullptr;
              }
              | NOT expr
              {
                  $$ = nullptr;
              }
              | INC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
                  $$ = $2;
              }
              | lvalue INC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  $$ = $1;
              }
              | DEC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
                  $$ = $2;
              }
              | lvalue DEC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  $$ = $1;
              }
              | primary
              {
                  $$ = $1;
              }
              ;

assignexpr    : lvalue ASSIGN expr
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  $$ = $1;
              }
              ;

primary       : lvalue
              {
                  $$ = $1;
              }
              | call
              {
                  $$ = $1;
              }
              | objectdef
              {
                  $$ = nullptr;
              }
              | LP funcdef RP
              {
                  $$ = $2;
              }
              | const
              {
                  $$ = nullptr;
              }
              ;

lvalue        : IDENTIFIER
              {
                  // Plain identifier reference
                  Symbol* sym = handlePlainIdentifier(symbolTable, *$1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
              }
              | LOCAL IDENTIFIER
              {
                  // Local identifier reference
                  Symbol* sym = handleLocalIdentifier(symbolTable, *$2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
              }
              | NS IDENTIFIER
              {
                  // Global identifier reference
                  Symbol* sym = handleGlobalIdentifier(symbolTable, *$2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
              }
              | member
              {
                  $$ = $1;
              }
              ;

member        : lvalue DOT IDENTIFIER
              {
                  /* For member access, return nullptr to indicate it's not the base symbol */
                  $$ = nullptr;
              }
              | lvalue LB expr RB
              {
                  /* For array access, return nullptr to indicate it's not the base symbol */
                  $$ = nullptr;
              }
              | call DOT IDENTIFIER
              {
                  /* For member access on call results, return nullptr */
                  $$ = nullptr;
              }
              | call LB expr RB
              {
                  /* For array access on call results, return nullptr */
                  $$ = nullptr;
              }
              ;

/* Completely revised call-related rules to fix segfault */
call          : call LP 
              {
                symbolTable.setInArgumentEvaluation(true);
                symbolTable.setArgumentFlag(true);
              }
              elist 
              {
                symbolTable.setInArgumentEvaluation(false);
              }
              RP
              {
                  if ($1 == nullptr) {
                      std::cerr << "DEBUG: NULL call expression in call" << std::endl;
                      YYERROR;
                  }
                  
                  /* Check if the call expression is a function */
                  if (!checkCallable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  $$ = $1;
              }
              | lvalue normcall
              {
                  if ($1 == nullptr) {
                      $$ = nullptr;
                  } else {
                      /* For normal calls, check if lvalue is callable */
                      if (!checkCallable(symbolTable, $1, yylineno)) {
                          YYERROR;
                      }
                      $$ = $1;
                  }
              }
              | lvalue methodcall
              {
                  /* For method calls, we don't check if the lvalue is callable */
                  $$ = $1;
              }
              | LP funcdef RP LP
              {
                symbolTable.setInArgumentEvaluation(true);
              }
              elist
              {
                symbolTable.setInArgumentEvaluation(false);
                symbolTable.setArgumentFlag(false);
              }
              RP
              {
                  /* Anonymous function call */
                  $$ = $2;
              }
              ;

normcall      : LP
              {
                symbolTable.setInArgumentEvaluation(true);
                symbolTable.setArgumentFlag(true);
              }
              elist
              {
                symbolTable.setInArgumentEvaluation(false);
                symbolTable.setArgumentFlag(false);
              }
              RP
              {
              }
              ;

methodcall    : DD IDENTIFIER LP
              {
                symbolTable.setInArgumentEvaluation(true);
                symbolTable.setArgumentFlag(true);
              }
              elist
              {
                symbolTable.setInArgumentEvaluation(false);
                symbolTable.setArgumentFlag(false);
              }
              RP
              {
              }
              ;
elist         : /* empty */
              {
              }
              | expr
              {
              }
              | expr COMMA elist
              {
              }
              ;

objectdef     : LB elist RB
              {
              }
              | LB indexed RB
              {
              }
              ;

indexed       : indexedelem
              {
              }
              | indexedelem COMMA indexed
              {
              }
              ;

indexedelem   : LAB expr COLON expr RAB
              {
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
              }
              ;

funcdef       : FUNCTION IDENTIFIER
              {
                  // Handle function definition start
                  Symbol* sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  // Enter function context - keep this if you're using contextTracker
                  contextTracker.enterFunction();
                  $<sym>$ = sym;  // Save function symbol for later
              }
              LP idlist RP
              function_body
              {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  // Exit function context - keep this if you're using contextTracker
                  contextTracker.exitFunction();
                  $$ = $<sym>3;  // Use the saved function symbol
              }
              | FUNCTION
              {
                  // Generate a unique name for anonymous function
                  static int anonymousFuncCounter = 0;
                  char uniqueName[32];
                  sprintf(uniqueName, "$%d", anonymousFuncCounter++);
                  
                  // Handle anonymous function definition
                  Symbol* sym = handleFunctionDefinition(symbolTable, uniqueName, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  // Enter function context - keep this if you're using contextTracker
                  contextTracker.enterFunction();
                  $<sym>$ = sym;  // Save function symbol for later
              }
              LP idlist RP
              function_body
              {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  // Exit function context - keep this if you're using contextTracker
                  contextTracker.exitFunction();
                  $$ = $<sym>2;  // Use the saved function symbol
              }
              ;


              function_body : LAB stmt_list RAB
              {
                  // No need to enter/exit scopes here - already done in handleFunctionDefinition
                  // No need to do anything with contextTracker here
              }
              ;

              
const         : INTEGER
              {
              }
              | FLOAT
              {
              }
              | STRING
              {
              }
              | NIL
              {
              }
              | TRUE
              {
              }
              | FALSE
              {
              }
              ;

idlist        : /* empty */
              {
              }
              | IDENTIFIER
              {
                  // First formal parameter - directly insert without checking for duplicates
                  Symbol* sym = nullptr;
                  
                  // Check for library function collision
                  if (symbolTable.isLibraryFunction(*$1)) {
                      std::cerr << "Error at line " << yylineno 
                                << ": Cannot shadow library function '" << *$1 << "'" << std::endl;
                      YYERROR;
                  } else {
                      // Just insert the parameter without duplicate check
                      symbolTable.setCurrentLine(yylineno);
                      symbolTable.insertFormalArg(*$1);
                  }
              }
              | IDENTIFIER COMMA idlist
              {
                  // Formal parameter followed by more parameters
                  // Check for library function collision
                  if (symbolTable.isLibraryFunction(*$1)) {
                      std::cerr << "Error at line " << yylineno 
                                << ": Cannot shadow library function '" << *$1 << "'" << std::endl;
                      YYERROR;
                  } else {
                      // Just insert the parameter without duplicate check
                      symbolTable.setCurrentLine(yylineno);
                      symbolTable.insertFormalArg(*$1);
                  }
              }
              ;
ifstmt : IF LP expr RP stmt ELSE stmt  /* Handle comment after condition */
       | IF LP expr RP stmt %prec LOWER_THAN_ELSE
       ;

whilestmt     : WHILE LP expr RP
              {
                  // Enter loop context before processing loop body
                  contextTracker.enterLoop();
              }
              stmt
              {
                  // Exit loop context after processing loop body
                  contextTracker.exitLoop();
              }
              ;

forstmt       : FOR LP elist SEMI expr SEMI elist RP
              {
                  // Enter loop context before processing loop body
                  contextTracker.enterLoop();
              }
              stmt
              {
                  // Exit loop context after processing loop body
                  contextTracker.exitLoop();
              }
              ;

returnstmt    : RETURN expr SEMI
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
              }
              | RETURN SEMI
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
              }
              ;


%%

void yyerror(const char* msg) {
    std::cerr << "Error at line " << yylineno << ": " << msg << std::endl;
}

int main(int argc, char *argv[]) {
    symbolTable.setCurrentLine(1);  // Start from line 1

    // Check if a file is provided as a command-line argument
    if (argc > 1) {
        // Open the file specified in the argument
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            std::cerr << "Cannot open file: " << argv[1] << std::endl;
            return 1;  // Return error if file cannot be opened
        }
    } else {
        // If no file provided, use stdin
        yyin = stdin;
    }

    // Debugging: Check if the file was successfully opened
    if (yyin == nullptr) {
        std::cerr << "Error: yyin is null!" << std::endl;
        return 1;
    }

    // Call the Bison-generated parser
    try {
        int result = yyparse();
        if (result != 0) {
            std::cerr << "Parser encountered an error." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Caught exception: " << e.what() << std::endl;
    }

    // Close the file if it was opened
    if (yyin != stdin) {
        fclose(yyin);
    }

    return 0;  // Return the result of the parser
}