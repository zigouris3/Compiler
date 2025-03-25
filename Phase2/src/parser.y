%{
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"


extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex(void);
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
SymbolTable symbolTable;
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

/* Define operator precedence (highest to lowest) */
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
                  std::cout << "program -> stmt_list" << std::endl;
                  
                  // At the end of parsing, print the symbol table
                  symbolTable.print();
              }
              ;

stmt_list     : stmt stmt_list
              {
                  std::cout << "stmt_list -> stmt stmt_list" << std::endl;
              }
              | /* empty */
              {
                  std::cout << "stmt_list -> empty" << std::endl;
              }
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

expr          : assignexpr
              {
                  std::cout << "expr -> assignexpr" << std::endl;
                  $$ = $1;
              }
              | expr PLUS expr
              {
                  std::cout << "expr -> expr + expr" << std::endl;
                  $$ = nullptr; // For expressions, we're not tracking intermediate symbols
              }
              | expr MINUS expr
              {
                  std::cout << "expr -> expr - expr" << std::endl;
                  $$ = nullptr;
              }
              | expr MULTI expr
              {
                  std::cout << "expr -> expr * expr" << std::endl;
                  $$ = nullptr;
              }
              | expr DIV expr
              {
                  std::cout << "expr -> expr / expr" << std::endl;
                  $$ = nullptr;
              }
              | expr MOD expr
              {
                  std::cout << "expr -> expr % expr" << std::endl;
                  $$ = nullptr;
              }
              | expr GT expr
              {
                  std::cout << "expr -> expr > expr" << std::endl;
                  $$ = nullptr;
              }
              | expr GTE expr
              {
                  std::cout << "expr -> expr >= expr" << std::endl;
                  $$ = nullptr;
              }
              | expr LT expr
              {
                  std::cout << "expr -> expr < expr" << std::endl;
                  $$ = nullptr;
              }
              | expr LTE expr
              {
                  std::cout << "expr -> expr <= expr" << std::endl;
                  $$ = nullptr;
              }
              | expr EQUAL expr
              {
                  std::cout << "expr -> expr == expr" << std::endl;
                  $$ = nullptr;
              }
              | expr NEQUAL expr
              {
                  std::cout << "expr -> expr != expr" << std::endl;
                  $$ = nullptr;
              }
              | expr AND expr
              {
                  std::cout << "expr -> expr and expr" << std::endl;
                  $$ = nullptr;
              }
              | expr OR expr
              {
                  std::cout << "expr -> expr or expr" << std::endl;
                  $$ = nullptr;
              }
              | term
              {
                  std::cout << "expr -> term" << std::endl;
                  $$ = $1;
              }
              ;

term          : LP expr RP
              {
                  std::cout << "term -> ( expr )" << std::endl;
                  $$ = $2;
              }
              | MINUS expr %prec UMINUS
              {
                  std::cout << "term -> -expr" << std::endl;
                  $$ = nullptr;
              }
              | NOT expr
              {
                  std::cout << "term -> not expr" << std::endl;
                  $$ = nullptr;
              }
              | INC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> ++lvalue" << std::endl;
                  $$ = $2;
              }
              | lvalue INC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> lvalue++" << std::endl;
                  $$ = $1;
              }
              | DEC lvalue
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $2, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> --lvalue" << std::endl;
                  $$ = $2;
              }
              | lvalue DEC
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> lvalue--" << std::endl;
                  $$ = $1;
              }
              | primary
              {
                  std::cout << "term -> primary" << std::endl;
                  $$ = $1;
              }
              ;

assignexpr    : lvalue ASSIGN expr
              {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, $1, yylineno)) {
                      YYERROR;
                  }
                  std::cout << "assignexpr -> lvalue = expr" << std::endl;
                  $$ = $1;
              }
              ;

primary       : lvalue
              {
                  std::cout << "primary -> lvalue" << std::endl;
                  $$ = $1;
              }
              | call
              {
                  std::cout << "primary -> call" << std::endl;
                  $$ = $1;
              }
              | objectdef
              {
                  std::cout << "primary -> objectdef" << std::endl;
                  $$ = nullptr;
              }
              | LP funcdef RP
              {
                  std::cout << "primary -> ( funcdef )" << std::endl;
                  $$ = $2;
              }
              | const
              {
                  std::cout << "primary -> const" << std::endl;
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
                  std::cout << "lvalue -> " << $1 << std::endl;
              }
              | LOCAL IDENTIFIER
              {
                  // Local identifier reference
                  Symbol* sym = handleLocalIdentifier(symbolTable, *$2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
                  std::cout << "lvalue -> local " << $2 << std::endl;
              }
              | NS IDENTIFIER
              {
                  // Global identifier reference
                  Symbol* sym = handleGlobalIdentifier(symbolTable, *$2, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  $$ = sym;
                  std::cout << "lvalue -> :: " << $2 << std::endl;
              }
              | member
              {
                  std::cout << "lvalue -> member" << std::endl;
                  $$ = $1;
              }
              ;

member        : lvalue DOT IDENTIFIER
              {
                  std::cout << "member -> lvalue . " << $3 << std::endl;
                  // For now, just pass through the lvalue symbol
                  $$ = $1;
              }
              | lvalue LB expr RB
              {
                  std::cout << "member -> lvalue [ expr ]" << std::endl;
                  // For now, just pass through the lvalue symbol
                  $$ = $1;
              }
              | call DOT IDENTIFIER
              {
                  std::cout << "member -> call . " << $3 << std::endl;
                  // For now, just pass through the call symbol
                  $$ = $1;
              }
              | call LB expr RB
              {
                  std::cout << "member -> call [ expr ]" << std::endl;
                  // For now, just pass through the call symbol
                  $$ = $1;
              }
              ;

call : call LP elist RP
     {
         if ($1 == nullptr) {
             std::cerr << "DEBUG: NULL call expression in call" << std::endl;
             YYERROR;
         }
         
         // Check if the call expression is a function
         if (!checkCallable(symbolTable, $1, yylineno)) {
             YYERROR;
         }
         std::cout << "call -> call ( elist )" << std::endl;
         $$ = $1;
     }
     | lvalue callsuffix
     {
         if ($1 == nullptr) {
             std::cerr << "DEBUG: NULL lvalue in call" << std::endl;
             YYERROR;
         }
         
         // Check if lvalue is callable
         if (!checkCallable(symbolTable, $1, yylineno)) {
             YYERROR;
         }
         std::cout << "call -> lvalue callsuffix" << std::endl;
         $$ = $1;
     }
     | LP funcdef RP LP elist RP
     {
         // Anonymous function call
         std::cout << "call -> ( funcdef ) ( elist )" << std::endl;
         $$ = $2;
     }
;

// Add this to the callsuffix rule
callsuffix    : normcall
              {
                  std::cout << "callsuffix -> normcall" << std::endl;
              }
              | methodcall
              {
                  std::cout << "callsuffix -> methodcall" << std::endl;
              }
              ;

// Add this to the normcall rule
normcall      : LP elist RP
              {
                  std::cout << "normcall -> ( elist )" << std::endl;
              }
              ;
methodcall    : DD IDENTIFIER LP elist RP
              {
                  std::cout << "methodcall -> .. " << $2 << " ( elist )" << std::endl;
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
                  std::cout << "elist -> expr , elist" << std::endl;
              }
              ;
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
                  std::cout << "indexed -> indexedelem , indexed" << std::endl;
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
                  std::cout << "block -> { (enter scope)" << std::endl;
              }
              stmt_list RAB
              {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                  std::cout << "block -> { stmt_list } (exit scope)" << std::endl;
              }
              ;

funcdef       : FUNCTION IDENTIFIER
              {
                  // Handle function definition start
                  Symbol* sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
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
                  std::cout << "funcdef -> function " << $2 << " ( idlist ) block" << std::endl;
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
                  std::cout << "funcdef -> function ( idlist ) block" << std::endl;
              }
              ;

const         : INTEGER
              {
                  std::cout << "const -> " << $1 << std::endl;
              }
              | FLOAT
              {
                  std::cout << "const -> " << $1 << std::endl;
              }
              | STRING
              {
                  std::cout << "const -> " << $1 << std::endl;
              }
              | NIL
              {
                  std::cout << "const -> nil" << std::endl;
              }
              | TRUE
              {
                  std::cout << "const -> true" << std::endl;
              }
              | FALSE
              {
                  std::cout << "const -> false" << std::endl;
              }
              ;

idlist        : /* empty */
              {
                  std::cout << "idlist -> empty" << std::endl;
              }
              | IDENTIFIER
              {
                  // First formal parameter
                  Symbol* sym = handleFormalParameter(symbolTable, *$1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << $1 << std::endl;
              }
              | IDENTIFIER COMMA idlist
              {
                  // Formal parameter followed by more parameters
                  Symbol* sym = handleFormalParameter(symbolTable, *$1, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << $1 << ", idlist" << std::endl;
              }
              ;

ifstmt        : IF LP expr RP stmt ELSE stmt
              {
                  std::cout << "ifstmt -> if ( expr ) stmt else stmt" << std::endl;
              }
              | IF LP expr RP stmt %prec LOWER_THAN_ELSE
              {
                  std::cout << "ifstmt -> if ( expr ) stmt" << std::endl;
              }
              ;

whilestmt     : WHILE LP expr RP stmt
              {
                  std::cout << "whilestmt -> while ( expr ) stmt" << std::endl;
              }
              ;

forstmt       : FOR LP elist SEMI expr SEMI elist RP stmt
              {
                  std::cout << "forstmt -> for ( elist ; expr ; elist ) stmt" << std::endl;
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