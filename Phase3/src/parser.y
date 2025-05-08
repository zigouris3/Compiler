%{
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"
#include "context_tracker.h"
#include "quads.h"


extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex(void);
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
ContextTracker contextTracker;
SymbolTable symbolTable(contextTracker);


%}

%union {
    std::string* str;
    int intval;
    float floatval;
    struct Symbol* sym;
    struct expr* exprVal;
    unsigned int quad;  
}


// Terminal tokens
%token <str> IDENTIFIER STRING COMMENT BLOCK_COMMENT SINGLE_LINE_COMMENT KEYWORD OPERATOR PUNCT_MARK NESTED_COMMENT UNKNOWN
%token <intval> INTEGER
%token <floatval> FLOAT
%token IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE
%token LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD


%type <exprVal> expr factor primary normal_call method_call lvalue assignexpr funcdef member
%type <exprVal> stmt stmt_list block ifstmt whilestmt forstmt returnstmt objectdef
%type <quad> M



/* Operator precedence (highest to lowest) */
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
                 //symbolTable.print();
              }
              ;


stmt_list     : stmt stmt_list
              {
                $$ = newexpr(nil_e);
                $$->nextlist = merge($1->nextlist, $2->nextlist);
              }
              | /* empty */
              {
                 $$ = newexpr(nil_e);  // Empty statement list has empty nextlist
              }
              ;

stmt          : expr SEMI {
                  $$ = newexpr(nil_e);
                  // No nextlist needs to be added here
                }
                | ifstmt {
                  $$ = $1;  // Pass through the nextlist from ifstmt
                }
                | whilestmt {
                  $$ = $1;  // Pass through the nextlist from whilestmt
                }
                | forstmt {
                  $$ = $1;  // Pass through the nextlist from forstmt
                }
                | returnstmt {
                  $$ = newexpr(nil_e);  // No nextlist needed for return
                }
              | BREAK SEMI
              {
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                   $$ = newexpr(nil_e);
                  $$->breaklist = newlist(nextquad());
                  emit(jump, nullptr, nullptr, nullptr);
              }
              | CONTINUE SEMI
              {
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                  $$ = newexpr(nil_e);
                  $$->continuelist = newlist(nextquad());
                  emit(jump, nullptr, nullptr, nullptr);
              }
               | block {
                $$ = $1;  // Pass through the nextlist from block
              }
              | funcdef {
                $$ = newexpr(nil_e);  // Function definitions don't need a nextlist
              }
              | SEMI {
                $$ = newexpr(nil_e);  // Empty statements don't need a nextlist
              }
              ;
expr
  : assignexpr           { $$ = $1; }

  | expr PLUS expr {
    expr* tempLeft = newtemp();
    emit(assign, $1, nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, $3, nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(add, tempLeft, tempRight, resultTemp);

    $$ = newexpr(arithexpr_e);
    $$->sym = resultTemp->sym;
    }
  | expr MINUS expr {
    expr* tempLeft = newtemp();
    emit(assign, $1, nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, $3, nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(sub, tempLeft, tempRight, resultTemp);

    $$ = newexpr(arithexpr_e);
    $$->sym = resultTemp->sym;
  }
  | expr MULTI expr {
    expr* tempLeft = newtemp();
    emit(assign, $1, nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, $3, nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(mul, tempLeft, tempRight, resultTemp);

    $$ = newexpr(arithexpr_e);
    $$->sym = resultTemp->sym;
  }
  | expr DIV expr {
    expr* tempLeft = newtemp();
    emit(assign, $1, nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, $3, nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(divi, tempLeft, tempRight, resultTemp);

    $$ = newexpr(arithexpr_e);
    $$->sym = resultTemp->sym;
  }
  | expr MOD expr {
    expr* tempLeft = newtemp();
    emit(assign, $1, nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, $3, nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(mod, tempLeft, tempRight, resultTemp);

    $$ = newexpr(arithexpr_e);
    $$->sym = resultTemp->sym;
  }
  | expr GT expr         {
       $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_greater, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr GTE expr        {
        $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_greatereq, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr LT expr         {
        $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_less, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr LTE expr        {
        $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_lesseq, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr EQUAL expr      {
      $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_eq, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr NEQUAL expr     {
       $$ = newexpr(boolexpr_e);
    
        // Set up for backpatching
        $$->truelist = newlist(nextquad());
        $$->falselist = newlist(nextquad() + 1);
        
        // Emit the conditional jump (will be backpatched later)
        emit(if_noteq, $1, $3, nullptr);
        
        // Emit the unconditional jump for the false case (will be backpatched later)
        emit(jump, nullptr, nullptr, nullptr);
    }
  | expr AND M expr {
    $$ = newexpr(boolexpr_e);
    
    // Backpatch the true cases from first expr to evaluate second expr
    backpatch($1->truelist, $3);
    
    // Result is true only if both expressions are true
    $$->truelist = $4->truelist;
    
    // Result is false if either expression is false
    $$->falselist = merge($1->falselist, $4->falselist);
}
  | expr OR M expr {
    $$ = newexpr(boolexpr_e);
    
    // Backpatch the false cases from first expr to evaluate second expr
    backpatch($1->falselist, $3);
    
    // Result is true if either expression is true
    $$->truelist = merge($1->truelist, $4->truelist);
    
    // Result is false only if both expressions are false
    $$->falselist = $4->falselist;
}
  | MINUS expr %prec UMINUS {
      $$ = newexpr(arithexpr_e);
      expr* tmp = newtemp();
      $$->sym = tmp->sym;
      emit(uminus, $2, nullptr, $$);
    }
  | NOT expr {
    $$ = newexpr(boolexpr_e);
    
    // Swap truelist and falselist
    $$->truelist = $2->falselist;
    $$->falselist = $2->truelist;
}

  | INC lvalue           {
      if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, $2, one, tmp);
      emit(assign, tmp, nullptr, $2);
      $$ = $2;
    }
  | lvalue INC           {
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, $1, one, tmp);
      emit(assign, tmp, nullptr, $1);
      $$ = $1;
    }
  | DEC lvalue           {
      if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, $2, one, tmp);
      emit(assign, tmp, nullptr, $2);
      $$ = $2;
    }
  | lvalue DEC           {
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, $1, one, tmp);
      emit(assign, tmp, nullptr, $1);
      $$ = $1;
    }

  | factor               { $$ = $1; }
  ;

factor      : LP expr RP
            {
                /* just unwrap the expr inside the () */
                $$ = $2;
                }

            /* everything else that can be a factor */
            | primary
                {
                if ($1->type == tableitem_e) {
                    $$ = emit_iftableitem($1);
                } else {
                    $$ = $1;
                }
                }
            ;


assignexpr
  : lvalue ASSIGN expr {
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;

      // If the RHS is a backpatched boolean, lower it into a real value:
      expr* r = $3;
      if (r->type == boolexpr_e) {
          r = emit_bool(r);
      }

      if ($1->type == tableitem_e) {
        emit(tablesetelem, $1, $1->index, r);
      } else {
        emit(assign, r, nullptr, $1);
      }

      $$ = $1;
    }
primary
  : lvalue                { $$ = $1; }
  | normal_call           { $$ = $1; }
  | method_call           { $$ = $1; }
  | /*objectdef*/         { /* table literals TBD */ }
  | LP funcdef RP         { $$ = $2; }
  | INTEGER               {
      $$ = newexpr(constnum_e);  $$->numConst  = $1;
    }
  | FLOAT                 {
      $$ = newexpr(constnum_e);  $$->numConst  = $1;
    }
  | STRING                {
      $$ = newexpr(conststring_e); $$->strConst = *$1;
    }
  | TRUE {
      // make a boolean‐expression, not just a constant
      $$ = newexpr(boolexpr_e);
      // true is “if_eq true true goto ___”
      $$->truelist = newlist(nextquad());
      emit(if_eq,
           newexpr_constbool(true),
           newexpr_constbool(true),
           nullptr);
      $$->falselist = newlist(nextquad());
      emit(jump, nullptr, nullptr, nullptr);
    }
  | FALSE {
      $$ = newexpr(boolexpr_e);
      // false is “if_eq false true goto ___”  (will never be taken)
      $$->truelist = newlist(nextquad());
      emit(if_eq,
           newexpr_constbool(false),
           newexpr_constbool(true),
           nullptr);
      $$->falselist = newlist(nextquad());
      emit(jump, nullptr, nullptr, nullptr);
    }
  | NIL                   {
      $$ = newexpr(nil_e);
    }
  ;


lvalue
  : IDENTIFIER {
      Symbol* sym = handlePlainIdentifier(symbolTable, *$1, yylineno);
      if (!sym) YYERROR;
      $$ = newexpr(var_e);
      $$->sym = sym;
    }
  | LOCAL IDENTIFIER {
      Symbol* sym = handleLocalIdentifier(symbolTable, *$2, yylineno);
      if (!sym) YYERROR;
      $$ = newexpr(var_e);
      $$->sym = sym;
    }
  | NS IDENTIFIER {
      Symbol* sym = handleGlobalIdentifier(symbolTable, *$2, yylineno);
      if (!sym) YYERROR;
      $$ = newexpr(var_e);
      $$->sym = sym;
    }
  | member             { $$ = $1; }
  ;


// member: build tableitem_e chain
member
  : lvalue DOT IDENTIFIER {
      $$ = newexpr(tableitem_e);
      $$->sym   = $1->sym;
      $$->index = newexpr_conststring(*$3);
    }
  | member DOT IDENTIFIER {
      $$ = newexpr(tableitem_e);
      $$->sym   = $1->sym;
      $$->index = newexpr_conststring(*$3);
    }
  | lvalue LB expr RB {
      $$ = newexpr(tableitem_e);
      $$->sym   = $1->sym;
      $$->index = $3;
    }
  | member LB expr RB {
      $$ = newexpr(tableitem_e);
      $$->sym   = $1->sym;
      $$->index = $3;
    }
  ;

/*-------------------------*/
/* 2) normal function call */
/*-------------------------*/
normal_call
  : primary LP elist RP
    {
      /* primary→function address */
      if (!checkCallable(symbolTable, $1->sym, yylineno)) YYERROR;
      emit(call, $1, nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      $$ = result;
    }
  ;

/*-------------------------*/
/* 3) method call (obj.method(...)) */
/*-------------------------*/
method_call
  : primary DD IDENTIFIER LP elist RP
    {
      /* build tableitem_e for obj.method */
      expr* meth = newexpr(tableitem_e);
      meth->sym   = $1->sym;
      meth->index = newexpr_conststring(*$3);

      /* fetch the function address */
      expr* funcAddr = emit_iftableitem(meth);

      /* first arg = the object itself */
      emit(param, $1, nullptr, nullptr);
      /* elist has done the rest */

      /* call + getretval */
      emit(call, funcAddr, nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      $$ = result;
    }
  ;
elist
  : /* empty */
    {
      /* no args → nothing to emit */
    }
  | expr_list
    { /* expr_list has already emitted all `param` quads */ }
  ;

expr_list
  : expr
    {
      /* push one arg */
      emit(param, $1, nullptr, nullptr);
    }
  | expr_list COMMA expr
    {
      /* push next arg */
      emit(param, $3, nullptr, nullptr);
    }
  ;
objectdef: LB RB {
    // Empty table
    expr* t = newexpr(newtable_e);
    t->sym = newtemp()->sym;
    emit(tablecreate, nullptr, nullptr, t);
    $$ = t;
}
| LB elist RB {
    // Table with elements in numeric indices
    expr* t = newexpr(newtable_e);
    t->sym = newtemp()->sym;
    emit(tablecreate, nullptr, nullptr, t);
    // Elements already processed by elist
    $$ = t;
}
| LB indexed RB {
    // Table with indexed elements
    expr* t = newexpr(newtable_e);
    t->sym = newtemp()->sym;
    emit(tablecreate, nullptr, nullptr, t);
    // Elements already processed by indexed
    $$ = t;
}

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
                   $$ = $3; 
              }
              ;

funcdef       : FUNCTION IDENTIFIER
                {
                /* create and enter the new function symbol */
                Symbol* sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                /* stash the Symbol* in the <sym> field of this production */
                $<sym>1 = sym;
                 emit(funcstart, nullptr, nullptr, newexpr_conststring(sym->name));
                }
                LP idlist RP function_body
                {
                /* exit function scope */
                contextTracker.exitFunction();
                symbolTable.exitScope(true);
                emit(funcend, nullptr, nullptr, newexpr_conststring($<sym>1->name));
                /* now wrap that Symbol* into an expr* */
                expr* fe = newexpr(programfunc_e);
                fe->sym = $<sym>1;
                $$ = fe;
                }

            /* anonymous function */
            | FUNCTION
                {
                /* generate a unique name */
                static int anonCount = 0;
                char tmpname[32];
                sprintf(tmpname, "$anon%d", anonCount++);
                Symbol* sym = handleFunctionDefinition(symbolTable, tmpname, yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                $<sym>1 = sym;
                }
                LP idlist RP function_body
                {
                symbolTable.exitScope(true);
                contextTracker.exitFunction();

                expr* fe = newexpr(programfunc_e);
                fe->sym = $<sym>1;
                $$ = fe;
                }
            ;


              function_body : LAB stmt_list RAB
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

idlist        : /* empty id list*/
              {
              }
              | IDENTIFIER
              {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *$1, yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              }
              | IDENTIFIER COMMA idlist
              {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *$1, yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              }
              ;
ifstmt : IF LP expr RP M stmt ELSE M stmt{
           // If expr is true, execute first stmt
          backpatch($3->truelist, $5);
          
          // If expr is false, execute second stmt
          backpatch($3->falselist, $8);
          
          // After either stmt, continue
          $$ = newexpr(nil_e);
          $$->nextlist = merge($6->nextlist, $9->nextlist);
          
          // Need to add a jump after first stmt to skip second stmt
          $6->nextlist = newlist(nextquad());
          emit(jump, nullptr, nullptr, nullptr);
        }
       | IF LP expr RP M stmt %prec LOWER_THAN_ELSE {
          backpatch($3->truelist, $5);
          // If expr is false, skip stmt
          // After stmt, continue with next statement
          $$ = newexpr(nil_e);
          $$->nextlist = merge($3->falselist, $6->nextlist);
        }
       
whilestmt: WHILE LP M expr RP 
           {
               contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
           }
           M stmt 
           {
               // If expr is true, execute stmt
               backpatch($4->truelist, $7);  // Changed from $6 to $7
               
               // After stmt, go back to evaluate expr
               backpatch($8->nextlist, $3);  // Changed from $7 to $8
               
               // Loop exit - if expr is false, exit loop
               $$ = newexpr(nil_e);
               $$->nextlist = $4->falselist;
               
               // Jump back to condition
               emit(jump, nullptr, nullptr, newexpr_constnum($3));
               
               // Handle breaks and continues
               if ($8->breaklist && !$8->breaklist->empty()) {  // Changed from $7 to $8
                   $$->nextlist = merge($$->nextlist, $8->breaklist);  // Changed from $7 to $8
               }
               
               if ($8->continuelist && !$8->continuelist->empty()) {  // Changed from $7 to $8
                   backpatch($8->continuelist, $3);  // Changed from $7 to $8
               }
               
               contextTracker.exitLoop();  // Exit loop context AFTER processing stmt
           }

forstmt: FOR LP elist SEMI 
         M         /* Position 5 marker for condition */
         expr SEMI 
         M         /* Position 8 marker for update */
         elist RP 
         {
            contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
         }
         M         /* This is now Position 12 marker for stmt (was 11) */
         stmt {
    // First elist is the initialization - already executed
    
    // M after initialization is the start of the condition ($5)
    
    // If expr is true, jump to stmt ($12 now instead of $11)
    backpatch($6->truelist, $12);
    
    // After stmt, jump to the update (elist3) ($8)
    backpatch($13->nextlist, $8);  // $13 now instead of $12
    
    // After update, jump back to condition
    emit(jump, nullptr, nullptr, newexpr_constnum($5));
    
    // If expr is false, exit loop
    $$ = newexpr(nil_e);
    $$->nextlist = $6->falselist;
    
    // Handle break and continue
    if ($13->breaklist && !$13->breaklist->empty()) {  // $13 now instead of $12
        $$->nextlist = merge($$->nextlist, $13->breaklist);
    }
    
    if ($13->continuelist && !$13->continuelist->empty()) {  // $13 now instead of $12
        backpatch($13->continuelist, $8);
    }
    
    contextTracker.exitLoop();  // Exit loop context AFTER processing stmt
}

returnstmt    : RETURN expr SEMI
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
                   emit(ret, $2, nullptr, nullptr);

                  $$ = newexpr(nil_e);
              }
              | RETURN SEMI
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
                    emit(ret, nullptr, nullptr, nullptr);
    
                    $$ = newexpr(nil_e);
              }
              
M: /* empty */ { $$ = currQuad; }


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
        }else {
             printQuads();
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