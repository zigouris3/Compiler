%{
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"
#include "context_tracker.h"
#include "quads.h"
#include "target_code.h"

static std::vector<unsigned> offsetStack;
extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex(void);
extern int yyparse();
extern FILE* yyin;
static std::vector<std::vector<unsigned>> pendingJumpStack(1);
// Global symbol table instance
ContextTracker contextTracker;
SymbolTable symbolTable(contextTracker);

expr* context_convert_expr(expr* e, bool need_concrete_value) {
    if (!e) return e;
    
    if (need_concrete_value && e->type == boolexpr_e && 
        (e->truelist || e->falselist)) {
        return emit_bool(e);
    }
    
    return e;
}
inline void addPendingJump(unsigned q) {
    pendingJumpStack.back().push_back(q);
}

inline void flushPendingFuncJumps() {
    auto &v = pendingJumpStack.back();
    if (v.empty()) return;
    unsigned target = nextquad();
    for (unsigned q : v) patchlabel(q, target);
    v.clear();
}

%}

%union {
    std::string* str;
    int intval;
    float floatval;
    struct Symbol* sym;
    struct expr* exprVal;
    unsigned int quad;  
    struct ForPrefixInfo* forPrefixInfoVal;
    
}


// Terminal tokens
%token <str> IDENTIFIER STRING COMMENT BLOCK_COMMENT SINGLE_LINE_COMMENT KEYWORD OPERATOR PUNCT_MARK NESTED_COMMENT UNKNOWN
%token <intval> INTEGER
%token <floatval> FLOAT
%token IF ELSE WHILE FOR FUNCTION RETURN BREAK CONTINUE AND NOT OR LOCAL TRUE FALSE NIL
%token ASSIGN PLUS MINUS MULTI DIV MOD EQUAL NEQUAL INC DEC GT LT GTE LTE
%token LAB RAB LB RB LP RP SEMI COMMA COLON NS DOT DD


%type <exprVal> expr primary normal_call method_call lvalue funcdef const
%type <exprVal> stmt stmt_list block ifstmt whilestmt forstmt returnstmt objectdef term nonfunc_stmt
%type <quad> whilestart 
%type <quad> M N
%type <quad> ifprefix elseprefix
%type <quad> whilecond


%type <intval>   funcbody

%type <exprVal> table_initializers      // For contents like [1, 2, 3]
%type <exprVal> assign_expr_val
%type <exprVal> indexed_initializers  // For contents like [{key:val}, ...]
%type <exprVal> single_indexed_init   // For one {key:val}
%type <exprVal> expr_list
%type <exprVal> elist
%type <sym> funcdef_head_named;
%type <sym> funcdef_head_anon;
%type <exprVal> logical_or_expr
%type <exprVal> logical_and_expr
%type <exprVal> equality_expr
%type <exprVal> relational_expr
%type <exprVal> additive_expr
%type <exprVal> multiplicative_expr
%type <exprVal> unary_expr
%type <forPrefixInfoVal> forprefix




/* Operator precedence (highest to lowest) */
%right ASSIGN 
%left OR
%left AND

%nonassoc EQUAL NEQUAL
%nonassoc GT GTE LT LTE
%right NOT 
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE
%left PLUS MINUS
%left MULTI DIV MOD 
%right INC DEC UMINUS 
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


stmt_list     : stmt M stmt_list 
              {
                if ($1) backpatch($1->nextlist, $2);
                $$ = newexpr(nil_e);
                if ($3) {
                    $$->nextlist = $3->nextlist;
                    // Merge break/continue lists
                    $$->breaklist = merge($1 ? $1->breaklist : nullptr, $3->breaklist);
                    $$->continuelist = merge($1 ? $1->continuelist : nullptr, $3->continuelist);
                } else {
                    $$->nextlist = nullptr;
                    $$->breaklist = $1 ? $1->breaklist : nullptr;
                    $$->continuelist = $1 ? $1->continuelist : nullptr;
                }
              }
              | /* empty */
              {
                 $$ = newexpr(nil_e);
                 $$->nextlist = nullptr;
                 $$->breaklist = nullptr;
                 $$->continuelist = nullptr;
              }
              ;

stmt
  : nonfunc_stmt              { $$ = $1; }
  | funcdef {
                resettemp();
                $$ = newexpr(nil_e);  // Function definitions don't need a nextlist
                if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
              }
  ;

nonfunc_stmt          :  
                expr SEMI {
                         if ($1 && $1->type == boolexpr_e &&
           ($1->truelist || $1->falselist))
           emit_bool($1);               /* ← adds “assign ^2 true/false” etc. */
                  resettemp();
                   flushPendingFuncJumps();
                  $$ = newexpr(nil_e);
                  $$->breaklist = nullptr;
                  $$->continuelist = nullptr;
                  // No nextlist needs to be added here
                }
                | ifstmt {
                  resettemp();
                   flushPendingFuncJumps();
                  $$ = $1;  // Pass through the nextlist from ifstmt
                  if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
                }
                | whilestmt {
                  resettemp();
                   flushPendingFuncJumps();
                  $$ = $1;  // Pass through the nextlist from whilestmt
                  if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
                }
                | forstmt {
                  resettemp();
                   flushPendingFuncJumps();
                  $$ = $1;  // Pass through the nextlist from forstmt
                  if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
                }
                | returnstmt {
                   flushPendingFuncJumps();
                  $$ = newexpr(nil_e);  // No nextlist needed for return
                  if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
                }
              | BREAK SEMI
              {
                resettemp();
                 flushPendingFuncJumps();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                   $$ = newexpr(nil_e);
                  if (!$$->continuelist) $$->continuelist = nullptr;
                  $$->breaklist = newlist(nextquad());
                  emit_jump(jump, nullptr, nullptr, 0);
              }
              | CONTINUE SEMI
              {
                resettemp();
                 flushPendingFuncJumps();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                  $$ = newexpr(nil_e);
                  $$->continuelist = newlist(nextquad());
                  if (!$$->breaklist) $$->breaklist = nullptr;
                  emit_jump(jump, nullptr, nullptr, 0);
              }
               | block {
                resettemp();
                 flushPendingFuncJumps();
                $$ = $1;  // Pass through the nextlist from block
                if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
              }
              
              | SEMI {
                resettemp();
                 flushPendingFuncJumps();
                $$ = newexpr(nil_e);  // Empty statements don't need a nextlist
                if (!$$->breaklist) $$->breaklist = nullptr;
                  if (!$$->continuelist) $$->continuelist = nullptr;
              }
              ;
expr          : assign_expr_val   { $$ = $1; }
              | logical_or_expr { $$ = $1; }
              ;

assign_expr_val
  : lvalue ASSIGN expr
    {
       flushPendingFuncJumps();          /* ← add this line */
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) {
        YYERROR;
      }
      
      // Convert boolean expressions with lists to concrete values
      expr* rhs_evaluated = $3;
      if (rhs_evaluated && rhs_evaluated->type == tableitem_e) {
        rhs_evaluated = emit_iftableitem(rhs_evaluated); 
      } else if (rhs_evaluated && rhs_evaluated->type == boolexpr_e && 
                 (rhs_evaluated->truelist || rhs_evaluated->falselist)) {
        rhs_evaluated = emit_bool(rhs_evaluated);  // Convert to concrete boolean value
      }

      // Rest of assignment logic remains the same...
      if (!$1) {
        yyerror("LHS of assignment is null");
        $$ = nullptr;
      }
      else if ($1->type == tableitem_e) {
        emit(tablesetelem, $1,          $1->index, rhs_evaluated);
        expr* assign_expr = emit_iftableitem($1);
        assign_expr->type = assignexpr_e;
        $$ = assign_expr;
      }
      else {
        emit(assign, rhs_evaluated, nullptr, $1);
        expr* assign_expr = newexpr(assignexpr_e);
        expr* tmp = newtemp();
        assign_expr->sym = tmp->sym;
        emit(assign, $1, nullptr, assign_expr);
        $$ = assign_expr;
      }
    }
  ;

        

logical_or_expr : logical_and_expr { $$ = $1; }
                | logical_or_expr OR 
                  { 
                    // Convert left operand and save state if needed
                    $<exprVal>1 = ensure_bool_expr($1); 
                  } 
                  M logical_and_expr 
                  { 
                    // Now $1 has been converted in the mid-rule action
                    expr* e1 = $<exprVal>1;  // Retrieve the converted left operand
                    expr* e2 = ensure_bool_expr($5);
                    
                    $$ = newexpr(boolexpr_e);
                    
                    // Create the merged lists
                    $$->truelist = merge(e1->truelist, e2->truelist);
                    $$->falselist = e2->falselist ? new quad_list(*e2->falselist) : nullptr;
                    
                    // Backpatch: if E1 is false, jump to M (start of E2 evaluation)
                    backpatch(e1->falselist, $4);
                    
                    // Clean up E1's falselist since it's been consumed
                    delete e1->falselist; 
                    e1->falselist = nullptr;
                }
                ;



logical_and_expr: equality_expr { $$ = $1; }
                | logical_and_expr AND 
                  { 
                    // Convert left operand
                    $<exprVal>1 = ensure_bool_expr($1); 
                  } 
                  M equality_expr 
                  { 
                    // Now $1 has been converted in the mid-rule action
                    expr* e1 = $<exprVal>1;  // Retrieve the converted left operand
                    expr* e2 = ensure_bool_expr($5);
                    
                    $$ = newexpr(boolexpr_e);
                    
                    // Apply short-circuit AND logic
                    $$->truelist = e2->truelist ? new quad_list(*e2->truelist) : nullptr;
                    $$->falselist = merge(e1->falselist, e2->falselist);
                    
                    // Backpatch: if E1 is true, jump to M (start of E2 evaluation)
                    backpatch(e1->truelist, $4);
                    
                    // Clean up E1's truelist since it's been consumed
                    delete e1->truelist; 
                    e1->truelist = nullptr;
                }
                ;


// Modify your relational expressions to create boolean expressions with lists
equality_expr : relational_expr             { $$ = $1; }
               | equality_expr EQUAL relational_expr
                {
                    /* force both operands to concrete temps */
                    expr* left  = emit_bool($1);          /* patches any pending lists */
                    expr* right = emit_bool($3);

                    $$ = newexpr(boolexpr_e);
                    $$->truelist  = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_eq, left, right, 0);     /* now compares real values */
                    emit_jump(jump, nullptr, nullptr, 0);
                }
              | equality_expr NEQUAL relational_expr   { 
                expr * left  = emit_bool($1);          /* patches any pending lists */
                    expr * right = emit_bool($3); 
                    $$ = newexpr(boolexpr_e);
                    $$->truelist = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_noteq, left, right, 0);  // Will be backpatched
                    emit_jump(jump, nullptr, nullptr, 0);  // Will be backpatched
                }
              ;

relational_expr : additive_expr               { $$ = $1; }
                | relational_expr LT additive_expr     { 
                  expr* left  = emit_bool($1);          /* patches any pending lists */
                    expr* right = emit_bool($3);
                    $$ = newexpr(boolexpr_e);
                    $$->truelist = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_less, left, right, 0);   // Will be backpatched
                    emit_jump(jump, nullptr, nullptr, 0);  // Will be backpatched
                }
                | relational_expr LTE additive_expr    {  
                    expr* left  = emit_bool($1);          /* patches any pending lists */
                    expr* right = emit_bool($3);
                    $$ = newexpr(boolexpr_e);
                    $$->truelist = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_lesseq, left, right, 0); // Will be backpatched
                    emit_jump(jump, nullptr, nullptr, 0);  // Will be backpatched
                }
                | relational_expr GT additive_expr     { 
                  expr* left  = emit_bool($1);          /* patches any pending lists */
                    expr* right = emit_bool($3);
                    $$ = newexpr(boolexpr_e);
                    $$->truelist = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_greater, left, right, 0); // Will be backpatched
                    emit_jump(jump, nullptr, nullptr, 0);  // Will be backpatched
                }
                | relational_expr GTE additive_expr    {  
                  expr* left  = emit_bool($1);          /* patches any pending lists */
                    expr* right = emit_bool($3);
                    $$ = newexpr(boolexpr_e);
                    $$->truelist = newlist(nextquad());
                    $$->falselist = newlist(nextquad() + 1);
                    emit_jump(if_greatereq, left, right, 0); // Will be backpatched  
                    emit_jump(jump, nullptr, nullptr, 0);  // Will be backpatched
                }
                ;

additive_expr
  : multiplicative_expr
      { $$ = $1; }
  | additive_expr PLUS multiplicative_expr
      {
         
         
         expr* res;
        if      (isTemp($1))   res = $1;
        else if (isTemp($3))   res = $3;
        else                   res = newtemp();

        emit(add, $1, $3, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
      }
  | additive_expr MINUS multiplicative_expr
      {
         expr* res;
        if      (isTemp($1))   res = $1;
        else if (isTemp($3))   res = $3;
        else                   res = newtemp();

        emit(sub, $1, $3, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
      }
  ;

multiplicative_expr
  : unary_expr
      { $$ = $1; }
  | multiplicative_expr MULTI unary_expr
      {
        expr* res;
        if      (isTemp($1))   res = $1;
        else if (isTemp($3))   res = $3;
        else                   res = newtemp();

        emit(mul, $1, $3, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
      }
  | multiplicative_expr DIV unary_expr
      {
        expr* res;
        if      (isTemp($1))   res = $1;
        else if (isTemp($3))   res = $3;
        else                   res = newtemp();

        emit(divi, $1, $3, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
      }
  | multiplicative_expr MOD unary_expr
      {
        expr* res;
        if      (isTemp($1))   res = $1;
        else if (isTemp($3))   res = $3;
        else                   res = newtemp();

        emit(mod, $1, $3, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
      }
  ;

term
  : primary
    { $$ = $1; }

  /* postfix x++ */
  | term INC
    {
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;

      // 1) capture the old value
      expr* old = newexpr(var_e);
      old->sym = newtemp()->sym;
      if ($1->type == tableitem_e) {
        expr* cur = emit_iftableitem($1);
        emit(assign, cur, nullptr, old);

        // 2) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, cur, one, cur);
        emit(tablesetelem, $1,         $1->index, cur);   /* new */
      }
      else {
        emit(assign, $1, nullptr, old);

        // 2) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, $1, one, $1);
      }

      // 3) yield the old value
      $$ = old;
    }

  /* postfix x-- */
  | term DEC
    {
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;

      expr* old = newexpr(var_e);
      old->sym = newtemp()->sym;
      if ($1->type == tableitem_e) {
        expr* cur = emit_iftableitem($1);
        emit(assign, cur, nullptr, old);

        expr* one = newexpr_constnum(1);
        emit(sub, cur, one, cur);
        emit(tablesetelem, $1,         $1->index, cur);   /* new */
      }
      else {
        emit(assign, $1, nullptr, old);

        expr* one = newexpr_constnum(1);
        emit(sub, $1, one, $1);
      }

      $$ = old;
    }

  /* prefix ++x */
  | INC term
    {
      if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;

      if ($2->type == tableitem_e) {
        // 1) get & update in-place
        expr* cur = emit_iftableitem($2);
        expr* one = newexpr_constnum(1);
        emit(add, cur, one, cur);
        emit(tablesetelem, $2,         $2->index, cur);   /* new */

        // 2) return that same temp as the result
        $$ = cur;
      }
      else {
        // 1) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, $2, one, $2);

        // 2) capture the new value
        expr* tmp = newexpr(var_e);
        tmp->sym = newtemp()->sym;
        emit(assign, $2, nullptr, tmp);
        $$ = tmp;
      }
    }

  /* prefix --x */
  | DEC term
    {
      if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;

      if ($2->type == tableitem_e) {
        // 1) get & update in-place
        expr* cur = emit_iftableitem($2);
        expr* one = newexpr_constnum(1);
        emit(sub, cur, one, cur);
        emit(tablesetelem, $2,         $2->index, cur);   /* new */

        // 2) return that same temp as the result
        $$ = cur;
      }
      else {
        expr* one = newexpr_constnum(1);
        emit(sub, $2, one, $2);

        expr* tmp = newexpr(var_e);
        tmp->sym = newtemp()->sym;
        emit(assign, $2, nullptr, tmp);
        $$ = tmp;
      }
    }
  ;


unary_expr : NOT unary_expr
    {
      // First ensure the operand is a boolean expression with lists
      expr* bool_expr = ensure_bool_expr($2);
      
      // For NOT, we simply swap truelist and falselist
      $$ = newexpr(boolexpr_e);
      $$->truelist = bool_expr->falselist;  // Swap
      $$->falselist = bool_expr->truelist;  // Swap
      
      // Don't delete the lists since we're transferring ownership
      bool_expr->truelist = nullptr;
      bool_expr->falselist = nullptr;
    }
  | MINUS unary_expr %prec UMINUS
    {
        expr* operand = $2;
        if (operand && operand->type == tableitem_e) {
            operand = emit_iftableitem(operand);
        }

        expr* res = isTemp(operand) ? operand : newtemp();
        emit(uminus, operand, nullptr, res);

        $$ = newexpr(arithexpr_e);
        $$->sym = res->sym;
    }
  | term
    { $$ = $1; }
  ;

// Primary is the highest precedence, forms the base of expressions
primary       : lvalue                { $$ = $1; }
              | normal_call           { $$ = $1; }
              | method_call           { $$ = $1; }
              | objectdef             { $$ = $1; }
              | LP expr RP            { $$ = $2; }
              | LP funcdef RP         { $$ = $2;
                                        flushPendingFuncJumps(); } 
              | const                 { $$ = $1; }
              ;



 lvalue
   : IDENTIFIER
     {
       Symbol* sym = handlePlainIdentifier(symbolTable, *$1, yylineno);
       if (!sym) YYERROR;
       $$ = lvalue_expr(sym);  // Use lvalue_expr instead of hardcoding var_e
     }
   | LOCAL IDENTIFIER
     {
       Symbol* sym = handleLocalIdentifier(symbolTable, *$2, yylineno);
       if (!sym) YYERROR;
       $$ = lvalue_expr(sym);  // Use lvalue_expr instead of hardcoding var_e
     }
   | NS IDENTIFIER
     {
       Symbol* sym = handleGlobalIdentifier(symbolTable, *$2, yylineno);
       if (!sym) YYERROR;
       $$ = lvalue_expr(sym);  // Use lvalue_expr instead of hardcoding var_e
     }

   /* left-recursive for both . and [] */
   | lvalue DOT IDENTIFIER
     {
       // flatten any prior table‐lookup
       expr* obj = flattenTableChain($1);
       // now build the ".IDENTIFIER" lookup
       $$ = newexpr(tableitem_e);
       $$->sym   = obj->sym;
       $$->index = newexpr_conststring(*$3);
     }
   | lvalue LB expr RB
     {
       // flatten the base
       expr* obj = flattenTableChain($1);
       // build the "[expr]" lookup
       $$ = newexpr(tableitem_e);
       $$->sym   = obj->sym;
       $$->index = $3;
     }
   ;
/*-------------------------*/
normal_call
  : primary LP elist RP
    {
       expr* funcAddr = flattenTableChain($1);
      if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

      std::vector<expr*> args_to_emit_in_reverse;
      expr* current_arg = $3;
      while(current_arg) {
         // Convert table items to actual values for parameters
         if (current_arg->type == tableitem_e) {
            current_arg = emit_iftableitem(current_arg);
         }
         // Convert boolean expressions to concrete values for parameters
         else if (current_arg->type == boolexpr_e && 
            (current_arg->truelist || current_arg->falselist)) {
            current_arg = emit_bool(current_arg);
         }
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
      }
      
      for (auto it_arg = args_to_emit_in_reverse.rbegin(); 
           it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
          emit(param, *it_arg, nullptr, nullptr); 
      }

      emit(call, funcAddr, nullptr, nullptr);    
      expr* result_temp = newtemp();
      emit(getretval, nullptr, nullptr, result_temp); 
      $$ = result_temp;
    }
      | normal_call DOT IDENTIFIER
        {
          expr* obj = flattenTableChain($1);
          $$ = newexpr(tableitem_e);
          $$->sym   = obj->sym;
          $$->index = newexpr_conststring(*$3);
        }

      | normal_call LB expr RB
        {
          expr* obj = flattenTableChain($1);
          $$ = newexpr(tableitem_e);
          $$->sym   = obj->sym;
          $$->index = $3;
        }
 
  ;


method_call
 : primary DD IDENTIFIER LP elist RP
     {
     expr* obj = flattenTableChain($1);
     expr* meth = newexpr(tableitem_e);
     meth->sym   = obj ? obj->sym : nullptr;
     meth->index = newexpr_conststring(*$3);
     expr* funcAddr = emit_iftableitem(meth);

     if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

     
     if(obj) emit(param, nullptr, nullptr, obj); 

     std::vector<expr*> args_to_emit_in_reverse;
     expr* current_arg = $5; // $5 is elist
     while(current_arg) {
         // Convert table items to actual values for parameters
         if (current_arg->type == tableitem_e) {
            current_arg = emit_iftableitem(current_arg);
         }
         // Convert boolean expressions to concrete values for parameters
         else if (current_arg->type == boolexpr_e && 
            (current_arg->truelist || current_arg->falselist)) {
            current_arg = emit_bool(current_arg);
         }
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
     }
     for (auto it_arg = args_to_emit_in_reverse.rbegin(); it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
         
         emit(param, nullptr, nullptr, *it_arg); 
     }
     
     emit(call, nullptr, nullptr, funcAddr);   

     expr* result_temp = newtemp();
     emit(getretval, nullptr, nullptr, result_temp); 
     $$ = result_temp;
     }
 ;


elist
  : /* empty */
    {
      $$ = nullptr;
    }
  | expr_list
    { $$ = $1; }
  ;

expr_list     : expr
                {
                    // This expr is the first (and only, for now) in the argument list.
                    // Its 'nextlist' field (interpreted as expr* next_in_arg_list) points to null.
                    $$ = $1;
                    if ($$) ((expr*)$$) ->nextlist = nullptr; // Cast nextlist to expr* for linking
                }
              | expr_list COMMA expr
                {
                    // $1 is the list built so far. $3 is the new expression argument.
                    // Append $3 to the list headed by $1.
                    if ($1) {
                        expr* head = $1;
                        // Traverse using nextlist, casting it to expr*
                        while( ((expr*)head)->nextlist != nullptr) {
                            head = (expr*)((expr*)head)->nextlist;
                        }
                        ((expr*)head)->nextlist = (quad_list*)$3; // Link: store $3 (expr*) into nextlist (quad_list*)
                    }
                    if ($3) ((expr*)$3)->nextlist = nullptr; // New tail
                    $$ = $1; // Return the head of the (now extended) list
                }
              ;
objectdef
  : LB RB
    {
      expr* t = newexpr(newtable_e);
      // allocate a temp and grab its symbol
      expr* tmp   = newtemp(); t->sym = tmp->sym;
      emit(tablecreate,    NULL,    NULL,     t);
      // 4) Make it the value of this literal
      $$ = t;
    }
  | LB table_initializers RB
    {
          expr* t = newexpr(newtable_e);
        expr* tempExpr = newtemp();
        t->sym = tempExpr->sym;
        emit(tablecreate, NULL, NULL, t);
      // populate:
      expr* el = $2;
      int idx = 0;
      while (el) {
          // literal index → tempnum
          expr* idx_expr = newexpr_constnum(idx++);
          emit(tablesetelem, t,        idx_expr, el); 
          el = (expr*)el->nextlist;
      }
      $$ = t;
    }
    | LB indexed_initializers RB
    {
         expr* t = newexpr(newtable_e);
    expr* tempExpr = newtemp();
    t->sym = tempExpr->sym;
    emit(tablecreate, NULL, NULL, t);
     expr* item = $2;
      while (item) {
       // item->index and item itself are already set
       emit(tablesetelem, t,           item->index, item);  /* new */
       item = (expr*)item->nextlist;
     }
      $$ = t;
    }
  ;

table_initializers
              : expr {
                    $$ = $1;
                    if ($$) ((expr*)$$) ->nextlist = nullptr; // Cast to expr* to access nextlist as expr* link
                }
              | table_initializers COMMA expr {
                    if ($1) {
                        expr* head = $1;
                        while( ((expr*)head)->nextlist != nullptr) {       // Cast
                            head = (expr*)((expr*)head)->nextlist;      // Cast
                        }
                        ((expr*)head)->nextlist = (quad_list*)$3;          // Cast: store expr* in quad_list* field
                    }
                    if ($3) ((expr*)$3)->nextlist = nullptr;              // Cast
                    $$ = $1;
                }
              ;

indexed_initializers
             : single_indexed_init
            {
              // head of the list
              $$ = $1;
              ((expr*)$$)->nextlist = NULL;
            }
          | indexed_initializers COMMA single_indexed_init
            {
              expr* head = $1;
              while (((expr*)head)->nextlist)
                head = (expr*)((expr*)head)->nextlist;
              ((expr*)head)->nextlist = (quad_list*) $3;
              ((expr*)$3)->nextlist = NULL;
              $$ = $1;
            }
          ;

// single_indexed_init remains the same as it doesn't deal with lists itself
single_indexed_init
              : LAB expr COLON expr RAB {
                    $$ = $4;
                    if ($$) {
                        $$->index = $2;
                    }
                }
              ;
block : LAB 
        { symbolTable.enterScope(false); }
        stmt_list RAB
        {
          symbolTable.exitScope();
          $$ = $3;  // Pass through the lists from stmt_list
          
        }
      ;

 funcdef : funcdef_head_named funcargs funcbody
                { 
                  Symbol* func_s = $1;
          
                  // 1) Leave the LOCAL space
                 
                  exitscopespace();


                  // 2) Record #locals, restore quad-offset
                  func_s->totalLocals = $3;
                  unsigned prev = offsetStack.back();
                  offsetStack.pop_back();
                  resetcurrscopeoffset(prev);
                  resetfunctionlocaloffset();
                  
                  exitscopespace();
                  // 3) Pop the function symbol & its symbol-table scope
                  contextTracker.exitFunction();
                  symbolTable.exitScope(true);   // ← must match the enterScope(true)

                  unsigned func_end_quad = nextquad(); // Quad where FUNCEND will be emitted
                  backpatch(func_s->returnExitList, func_end_quad); // Patch all returns to jump HERE
                  delete func_s->returnExitList; func_s->returnExitList = nullptr; // Clean up
                  // 5) Finally emit the FUNCEND and patch the original jump-over
                   flushPendingFuncJumps();   // patch jumps that belong to this function
                  emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                  // patchlabel(func_s->aux_quad_val, nextquad());

                  expr* fe = newexpr(programfunc_e);
                  fe->sym = func_s;
                  $$ = fe;
                 
                  pendingJumpStack.pop_back();
              }
              | funcdef_head_anon  funcargs funcbody
                { // Final action for anonymous function
                    Symbol* func_s = $1; // $1 is funcdef_head_anon's $$
                   
                    exitscopespace();  

                    // 2. record how many locals we saw
                    func_s->totalLocals = $3;  

                    // 3. restore outer offset
                    unsigned prevOffset = offsetStack.back();  // assumes you pushed it earlier
                    offsetStack.pop_back();
                    // 2) Reset the current-scope offset to that value:
                    resetcurrscopeoffset(prevOffset);     
                    // 3) When you next re-enter LOCAL space, zero its counter:
                    resetfunctionlocaloffset();
                    
                    exitscopespace();
                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);
                    unsigned func_end_quad = nextquad(); // Quad where FUNCEND will be emitted
                    backpatch(func_s->returnExitList, func_end_quad); // Patch all returns to jump HERE
                    delete func_s->returnExitList; func_s->returnExitList = nullptr; // Clean up
                    flushPendingFuncJumps();
                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    // patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    $$ = fe;
                       // patch jumps that belong to this function
                  pendingJumpStack.pop_back();
                }
              ;

// Intermediate rule for the head of a NAMED function definition
funcdef_head_named : FUNCTION IDENTIFIER
    {
        unsigned jump_over_body = nextquad();
        emit_jump(jump, nullptr, nullptr, 0);

        // 2. Register the function symbol & enter its scope
        Symbol* func_sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
        
        if (!func_sym) YYERROR;
           
        func_sym->returnExitList = nullptr; 
        contextTracker.enterFunction(func_sym);
        offsetStack.push_back(currscopeoffset());
        enterscopespace();            /* now in formal‐arg space */
        resetformalargoffset(); 
          

        func_sym->aux_quad_val = jump_over_body;
        addPendingJump(jump_over_body);

        emit(funcstart, nullptr, nullptr, make_func_expr(func_sym));   // was string
        pendingJumpStack.emplace_back();
        $$ = func_sym; // The semantic value of funcdef_head_named is the Symbol*
      
    }
    ;

// Intermediate rule for the head of an ANONYMOUS function definition
funcdef_head_anon : FUNCTION
    {
        unsigned jump_over_body = nextquad();
        emit_jump(jump, nullptr, nullptr, 0);

        static int anonCount = 0;
        char tmpname_buffer[32];
        sprintf(tmpname_buffer, "$%d", anonCount++);
        Symbol* func_sym = handleFunctionDefinition(symbolTable, std::string(tmpname_buffer), yylineno);
        if (!func_sym) YYERROR;
        func_sym->returnExitList = nullptr;
        contextTracker.enterFunction(func_sym);
                // — same formal‐arg setup as named head —
        offsetStack.push_back(currscopeoffset());
        enterscopespace();            /* now in FORMAL‐ARG space */
       resetformalargoffset();

        func_sym->aux_quad_val = jump_over_body; // Store jump quad
        addPendingJump(jump_over_body);

        emit(funcstart, nullptr, nullptr, make_func_expr(func_sym));   // was string
        pendingJumpStack.emplace_back();
        $$ = func_sym; // The semantic value of funcdef_head_anon is the Symbol*
        
    }
    ;

    funcargs
  : LP idlist RP
    {
      enterscopespace();           /* now in LOCAL space for locals */
      resetfunctionlocaloffset(); /* start locals offset at 0 */
    }
  ;

funcbody
   : block
     {
        unsigned totalLocals = currscopeoffset();   /* lecture: $funcbody */
       
        exitscopespace();                           /* leave locals space */
        $$ = totalLocals;                           /* pass up #locals */
     }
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



ifprefix : IF LP expr RP {
    // Convert expression to boolean form if needed
    expr* condition = emit_bool($3);
    // Now emit the if test on the concrete value
    emit_jump(if_eq, condition, newexpr_constbool(true), nextquad() + 2);
    $$ = nextquad();
    emit_jump(jump, nullptr, nullptr, 0);  // Jump to else/end - will be patched
}
;

elseprefix : ELSE {
            
              $$ = nextquad(); // $$ is now unsigned int
             emit_jump(jump, nullptr, nullptr, 0); // Placeholder target, will be patched
          }
          ;

ifstmt: ifprefix stmt %prec LOWER_THAN_ELSE{ 
    // Patch the false jump to the end
    patchlabel($1, nextquad());
    $$ = $2;
}
| ifprefix stmt elseprefix stmt { 
    // Patch the false jump to the else part
    patchlabel($1, $3 + 1);
    // Patch the else jump to the end
    patchlabel($3, nextquad());
    $$ = $4;
}
;
whilestart: WHILE {
    contextTracker.enterLoop();
    $$ = nextquad();
}
;

whilecond: LP expr RP {
    // First ensure it's a boolean expression with lists
    expr* bool_val = emit_bool($2);
    
    // Generate the actual while condition test
    emit_jump(if_eq, bool_val, newexpr_constbool(true), nextquad() + 2);
    $$ = nextquad();
    emit_jump(jump, nullptr, nullptr, 0); // Will be patched to loop exit
}
;


whilestmt: whilestart whilecond stmt {
    emit_jump(jump, nullptr, nullptr, $1); // Jump back to loop start
    patchlabel($2, nextquad()); // Patch the false exit
    
    if ($3) {
        backpatch($3->breaklist, nextquad());
        backpatch($3->continuelist, $1);
        delete $3->breaklist; $3->breaklist = nullptr;
        delete $3->continuelist; $3->continuelist = nullptr;
    }
    
    contextTracker.exitLoop();
    $$ = newexpr(nil_e);
    $$->nextlist = nullptr;
}
;
            
/* forprefix: record where the test lives, emit a single if_eq */
forprefix : FOR LP elist SEMI M expr SEMI {
    contextTracker.enterLoop();
    ForPrefixInfo* info = new ForPrefixInfo();
    info->cond_start_label = $5;
    
    expr* bool_val = emit_bool($6);
    
    // Now emit the actual test
    emit_jump(if_eq, bool_val, newexpr_constbool(true), 0); // Will be backpatched
    info->true_list = newlist(nextquad() - 1);
    
    info->false_list = newlist(nextquad());
    emit_jump(jump, nullptr, nullptr, 0); // Will be backpatched
    
    $$ = info;
}
;


/*  : N1=false-exit, N2=loop-back, N3=closure */
 forstmt
   : forprefix 
     elist RP
     N           /* N2: jump‐back into body */
     stmt
     N           /* N3: closure jump back to update */
     {
       unsigned N2 = $4;
       unsigned N3 = $6;
       ForPrefixInfo* prefix = $1;

       /* 1) true‐branch → start of body = (N2 + 1) */
       backpatch(prefix->true_list, N2 + 1);

       /* 2) false‐exit → nextquad() (fall‐through past loop) */
       backpatch(prefix->false_list, nextquad());

       /* 3) loop‐back → re‐evaluate at cond_start_label (M) */
       patchlabel(N2, prefix->cond_start_label);

       /* 4) closure → after the update expression (elist) */
       patchlabel(N3, prefix->false_list->at(0) + 1);

       /* 5) break/continue inside the body */
       if ($5) {  // $5 is stmt
         backpatch($5->breaklist, nextquad());
              unsigned cont_target =
              ($2 != nullptr) ? prefix->false_list->at(0) + 1   // first quad of “14-0”
                        : prefix->cond_start_label;       // no update-expr case
    backpatch($5->continuelist, cont_target);
         delete $5->breaklist; 
         $5->breaklist = nullptr;
         delete $5->continuelist; 
         $5->continuelist = nullptr;
       }

       /* clean up */
       delete prefix->true_list;
       delete prefix->false_list;
       delete prefix;
       contextTracker.exitLoop();
       $$ = newexpr(nil_e);
       $$->nextlist = nullptr;
     }

     
returnstmt
  : RETURN expr SEMI
    {
      if (!contextTracker.isInFunction()) { yyerror("Return outside function"); YYERROR; }
      expr* return_value_expr = $2;
      if (return_value_expr && return_value_expr->type == boolexpr_e) {
          return_value_expr = emit_bool(return_value_expr);
      }
      emit(ret, nullptr, nullptr, return_value_expr); // Return value in q.result

      // Emit jump to be patched to funcend
      unsigned jump_to_funcend_quad = nextquad();
     emit_jump(jump, nullptr, nullptr, 0); // Placeholder target

      Symbol* current_func = contextTracker.getCurrentFunctionSymbol();
      if (current_func) {
          if (!current_func->returnExitList) current_func->returnExitList = new quad_list();
          current_func->returnExitList->push_back(jump_to_funcend_quad);
      } else { yyerror("Internal: No current function for return"); }
      $$ = newexpr(nil_e);
    }
  | RETURN SEMI
    {
      if (!contextTracker.isInFunction()) { yyerror("Return outside function"); YYERROR; }
      emit(ret, nullptr, nullptr, nullptr);

      unsigned jump_to_funcend_quad = nextquad();
      emit_jump(jump, nullptr, nullptr, 0);

      Symbol* current_func = contextTracker.getCurrentFunctionSymbol();
      if (current_func) {
          if (!current_func->returnExitList) current_func->returnExitList = new quad_list();
          current_func->returnExitList->push_back(jump_to_funcend_quad);
      } else { yyerror("Internal: No current function for return"); }
      $$ = newexpr(nil_e);
    }
  ;
              
M:
  {
    $$ = nextquad();
  }
;

N : /* empty */
    {
        $$ = nextquad(); // Quad number where this jump will be emitted
        emit_jump(jump, nullptr, nullptr, 0); // Emit placeholder jump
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
          flushPendingFuncJumps();
             printQuads();
              // Generate target code
            std::cout << "Generating target code..." << std::endl;
            generate_all();
            
            // Print target code in text format for debugging
            print_instructions();
            
            // Generate binary file
            generate_binary_file("alpha.abc");
            
            std::cout << "Target code generation complete!" << std::endl;
            std::cout << "Generated " << currInstr << " instructions" << std::endl;
            std::cout << "String constants: " << stringConsts.size() << std::endl;
            std::cout << "Number constants: " << numConsts.size() << std::endl;
            std::cout << "User functions: " << userFuncs.size() << std::endl;
            std::cout << "Library functions used: " << namedLibfuncs.size() << std::endl;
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