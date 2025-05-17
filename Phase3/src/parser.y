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
struct expr *savedL;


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


%type <exprVal> expr factor primary normal_call method_call lvalue assignexpr funcdef member const
%type <exprVal> stmt stmt_list block ifstmt whilestmt forstmt returnstmt objectdef
%type <quad> whilestart whilecond 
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
                  resettemp();
                  $$ = newexpr(nil_e);
                  // No nextlist needs to be added here
                }
                | ifstmt {
                  resettemp();
                  $$ = $1;  // Pass through the nextlist from ifstmt
                }
                | whilestmt {
                  resettemp();
                  $$ = $1;  // Pass through the nextlist from whilestmt
                }
                | forstmt {
                  resettemp();
                  $$ = $1;  // Pass through the nextlist from forstmt
                }
                | returnstmt {
                  $$ = newexpr(nil_e);  // No nextlist needed for return
                }
              | BREAK SEMI
              {
                resettemp();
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
                resettemp();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                  $$ = newexpr(nil_e);
                  $$->continuelist = newlist(nextquad());
                  emit(jump, nullptr, nullptr, nullptr);
              }
               | block {
                resettemp();
                $$ = $1;  // Pass through the nextlist from block
              }
              | funcdef {
                resettemp();
                $$ = newexpr(nil_e);  // Function definitions don't need a nextlist
              }
              | SEMI {
                resettemp();
                $$ = newexpr(nil_e);  // Empty statements don't need a nextlist
              }
              ;
expr
  : assignexpr           { $$ = $1; }

    | expr PLUS expr {
    expr* res = isTemp($1) ? $1 : newtemp();
    emit(add,  $1, $3, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
| expr MINUS expr {
    expr* res = isTemp($1) ? $1 : newtemp();
    emit(sub,  $1, $3, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
| expr MULTI expr {
    expr* res = isTemp($1) ? $1 : newtemp();
    emit(mul,  $1, $3, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
| expr DIV expr {
    expr* res = isTemp($1) ? $1 : newtemp();
    emit(divi, $1, $3, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
| expr MOD expr {
    expr* res = isTemp($1) ? $1 : newtemp();
    emit(mod,  $1, $3, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
  | expr LT   expr { $$ = emit_relop($1, $3, if_less); }      // “<”
  | expr LTE  expr { $$ = emit_relop($1, $3, if_lesseq); }    // “<=”
  | expr GT   expr { $$ = emit_relop($1, $3, if_greater); }   // “>”
  | expr GTE  expr { $$ = emit_relop($1, $3, if_greatereq); } // “>=”
  | expr EQUAL expr { $$ = emit_relop($1, $3, if_eq); }       // “==”
  | expr NEQUAL expr{ $$ = emit_relop($1, $3, if_noteq); }    // “!=”
   | expr AND
    { 
      /* 1) as soon as you see “AND”, turn the LHS into a partial‐bool */
      savedL = ($1->type==boolexpr_e ? $1 : make_bool($1));
    }
    M expr
    {
      /* 2) backpatch all LHS‐true exits to the spot marked by M ($2) */
      backpatch(savedL->truelist, $4);

      /* 3) ensure RHS is also in partial‐bool form */
      expr *R = ($5->type==boolexpr_e ? $5 : make_bool($5));

      /* 4) build the combined boolean expr */
      $$ = newexpr(boolexpr_e);
      $$->truelist  = R->truelist;                            // only true if RHS is true
      $$->falselist = merge(savedL->falselist, R->falselist); // false if either side is false
    }

  /* OR */
  | expr OR
    {
      /* 1) partial‐bool the LHS now */
      savedL = ($1->type==boolexpr_e ? $1 : make_bool($1));
    }
    M expr
    {
      /* 2) backpatch all LHS‐false exits to here ($2) */
      backpatch(savedL->falselist, $4);

      /* 3) partial‐bool the RHS */
      expr *R = ($5->type==boolexpr_e ? $5 : make_bool($5));

      /* 4) combine into one boolean expr */
      $$ = newexpr(boolexpr_e);
      $$->truelist  = merge(savedL->truelist,  R->truelist); // true if either side true
      $$->falselist = R->falselist;                         // false only if both false
    }
  | MINUS expr %prec UMINUS {
    expr* res = isTemp($2) ? $2 : newtemp();
    emit(uminus, $2, nullptr, res);
    $$ = newexpr(arithexpr_e);
    $$->sym = res->sym;
}
  | NOT expr {
      expr* operand = ($2->type==boolexpr_e ? $2 : make_bool($2));
      $$ = newexpr(boolexpr_e);
      $$->truelist  = operand->falselist;
      $$->falselist = operand->truelist;
  }

  | INC lvalue {
    // prefix 
    if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;
    if ($2->type == tableitem_e) {
      // tableMember: read old, add 1, store back, return new
      expr* old = emit_iftableitem($2);
      expr* one = newexpr_constnum(1);
      expr* added = newtemp();
      emit(add, old, one, added);
      emit(tablesetelem, $2->index, added, $2);
      $$ = emit_iftableitem($2);
    } else {
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, $2, one, tmp);
      emit(assign, tmp, nullptr, $2);
      $$ = $2;
    }
  }
| lvalue INC {
    // postfix 
    if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
    if ($1->type == tableitem_e) {
      expr* old = emit_iftableitem($1);
      expr* one = newexpr_constnum(1);
      expr* added = newtemp();
      emit(add, old, one, added);
      emit(tablesetelem, $1->index, added, $1);
      $$ = old;
    } else {
      expr* old = newexpr(arithexpr_e); old->sym = $1->sym;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, $1, one, tmp);
      emit(assign, tmp, nullptr, $1);
      $$ = old;
    }
  }
| DEC lvalue {
    // prefix --
    if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;
    if ($2->type == tableitem_e) {
      expr* old = emit_iftableitem($2);
      expr* one = newexpr_constnum(1);
      expr* subd = newtemp();
      emit(sub, old, one, subd);
      emit(tablesetelem, $2->index, subd, $2);
      $$ = emit_iftableitem($2);
    } else {
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, $2, one, tmp);
      emit(assign, tmp, nullptr, $2);
      $$ = $2;
    }
  }
| lvalue DEC {
    // postfix --
    if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
    if ($1->type == tableitem_e) {
      expr* old = emit_iftableitem($1);
      expr* one = newexpr_constnum(1);
      expr* subd = newtemp();
      emit(sub, old, one, subd);
      emit(tablesetelem, $1->index, subd, $1);
      $$ = old;
    } else {
      expr* old = newexpr(arithexpr_e); old->sym = $1->sym;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, $1, one, tmp);
      emit(assign, tmp, nullptr, $1);
      $$ = old;
    }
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
      /* 1) Flatten RHS booleans if needed */
      expr* rhs = $3;
      if (rhs->type == boolexpr_e) rhs = emit_bool(rhs);

      if ($1->type == tableitem_e) {
        /* 2a) Store into the table */
          emit(tablesetelem,
         $1->index,   // ARG1 = index
         rhs,         // ARG2 = value
         $1);         // RESULT = table
        /* 2b) Chain‐get that element back as the value of the whole “lvalue=…” */
        $$ = emit_iftableitem($1);
        $$->type = assignexpr_e;
      }
      else {
        /* 3) Simple variable assignment */
        emit(assign, rhs, nullptr, $1);
        /* 4) Chain into a hidden temp for the value of the expression */
        expr* tmp = newexpr(assignexpr_e);
        tmp->sym = newtemp()->sym;
        emit(assign, $1, nullptr, tmp);
        $$ = tmp;
      }
  }
;




primary
  : lvalue { $$ = emit_iftableitem($1); }
  | normal_call           { $$ = $1; }
  | method_call           { $$ = $1; }
  | /*objectdef*/         { /* table literals TBD */ }
  | LP funcdef RP         { $$ = $2; }
  | const                 { $$ = $1; }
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
      $$ = member_item($1, *$3);
    }
  | member DOT IDENTIFIER {
      $$ = member_item($1, *$3);
    }
  | lvalue LB expr RB {
      expr* base = emit_iftableitem($1);
      $$ = newexpr(tableitem_e);
      $$->sym   = base->sym;
      $$->index = $3;
    }
  | member LB expr RB {
      expr* base = emit_iftableitem($1);
      $$ = newexpr(tableitem_e);
      $$->sym   = base->sym;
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
           // flatten any chained table lookups
      expr* funcAddr = flattenTableChain($1);
     emit(call, funcAddr, nullptr, nullptr);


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

              
const
  : INTEGER     { $$ = newexpr_constnum($1); }
  | FLOAT       { $$ = newexpr_constnum($1); }
  | STRING      { $$ = newexpr_conststring(*$1); }
  | NIL         { $$ = newexpr(nil_e); }
  | TRUE        { $$ = newexpr_constbool(true); }
  | FALSE       { $$ = newexpr_constbool(false); }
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
          expr* bexpr = make_bool($3);
          
          // If expr is true, execute first stmt
          backpatch(bexpr->truelist, $5);
          
          // If expr is false, execute second stmt
          backpatch(bexpr->falselist, $8);
          
          // Create a jump to skip the else part when if-branch executes
          quad_list* skipElse = newlist(nextquad());
          emit(jump, nullptr, nullptr, nullptr);
          
          // Backpatch the skip jump after we know where to jump to
          backpatch(skipElse, nextquad());
          
          // After either stmt, continue
          $$ = newexpr(nil_e);
          $$->nextlist = merge($6->nextlist, $9->nextlist);
      }
       | IF LP expr RP M stmt %prec LOWER_THAN_ELSE {
           expr* bexpr = make_bool($3);
            backpatch(bexpr->truelist, $5);
            // If expr is false, skip stmt
            // After stmt, continue with next statement
            $$ = newexpr(nil_e);
            $$->nextlist = merge(bexpr->falselist, $6->nextlist);
        }
       
whilestart
  : WHILE
    {
      contextTracker.enterLoop();
      $<quad>1 = nextquad();    
    }
  ;

/* 2) Build & flatten the condition into a temp + emit IF_EQ(tmp,TRUE) */
whilecond
  : LP expr RP
    {
      /* 1) Flatten into one temp (handle both boolexpr and non-bool) */
      expr* tmp = emit_bool($2);

      /* 2) Test it to jump into the body on true */
      $<quad>1 = nextquad();
      emit(if_eq, tmp, newexpr_constbool(true), nullptr);
    }
  ;

/* 3) Patch the body‐entry, loop‐back & exit‐list */
whilestmt
  : whilestart whilecond M stmt
    {
      /* 1) Patch the if_eq (quad in $2) to land at the body start ($3) */
      backpatch(newlist($2), $3);

      /* 2) After the body ($4), jump back to the loop-back ($1) */
      backpatch($4->nextlist, $1);
      emit(jump, nullptr, nullptr, newexpr_constnum($1));

      /* 3) Build the exit list from any breaks in $4 */
      $$ = newexpr(nil_e);
      $$->nextlist = merge($4->breaklist, newlist(nextquad()));

      contextTracker.exitLoop();
    }
  ;
forstmt: FOR LP elist SEMI 
         M         /* Position 5 marker for condition */
         expr SEMI 
         {
             // Make sure the condition is a boolean expression
             if ($6->type != boolexpr_e) {
                 $6 = make_bool($6);
             }
         }      /* This embedded action is position 8 */
         M         /* Position 9 marker for update */
         elist RP 
         {
            contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
         }      /* This embedded action is position 12 */
         M         /* Position 13 marker for stmt */
         stmt {
    // First elist is the initialization - already executed
    
    // M after initialization is the start of the condition ($5)
    
    // If expr is true, jump to stmt ($13 now)
    backpatch($6->truelist, $13);
    
    // After stmt, jump to the update (elist2) ($9)
    backpatch($14->nextlist, $9);  // $14 is the stmt
    
    // After update, jump back to condition
    emit(jump, nullptr, nullptr, newexpr_constnum($5));
    
    // If expr is false, exit loop
    $$ = newexpr(nil_e);
    $$->nextlist = $6->falselist;
    
    // Handle break and continue
    if ($14->breaklist && !$14->breaklist->empty()) {  // $14 is the stmt
        $$->nextlist = merge($$->nextlist, $14->breaklist);
    }
    
    if ($14->continuelist && !$14->continuelist->empty()) {  // $14 is the stmt
        backpatch($14->continuelist, $9);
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
              
M:
  {
    $$ = nextquad();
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
        }else {
           printJumpQuads();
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