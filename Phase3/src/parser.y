%{
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"
#include "context_tracker.h"
#include "quads.h"

static std::vector<unsigned> offsetStack;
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
%type <exprVal> stmt stmt_list block ifstmt whilestmt forstmt returnstmt objectdef term
%type <quad> whilestart 
%type <quad> M N
%type <quad> ifprefix elseprefix
%type <quad> while_condition_test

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


stmt_list     : stmt M stmt_list // $1=prev_stmt, $2=M_quad (start of next_stmt_list), $3=next_stmt_list
              {
                if ($1) backpatch($1->nextlist, $2); // Patch prev_stmt's fall-through/exits to start of next
                $$ = newexpr(nil_e);
                if ($3) $$->nextlist = $3->nextlist; // Overall nextlist is from the tail
                else $$->nextlist = nullptr;
              }
              | /* empty */
              {
                 $$ = newexpr(nil_e);
                 $$->nextlist = nullptr;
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
expr          : assign_expr_val   { $$ = $1; }
              | logical_or_expr { $$ = $1; }
              ;

assign_expr_val
  : lvalue ASSIGN expr
    {
      // 1. Ensure LHS is assignable
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) {
        YYERROR;
      }
      

      // 2. Evaluate the RHS (and fold bools)
      expr* rhs_evaluated = $3;
       if (rhs_evaluated && rhs_evaluated->type == tableitem_e) {
        rhs_evaluated = emit_iftableitem(rhs_evaluated); // <<< ADD THIS
      }else if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
        rhs_evaluated = emit_bool(rhs_evaluated);
      }

      // 3. Null‐lhs check
      if (!$1) {
        yyerror("LHS of assignment is null");
        $$ = nullptr;
      }
      // 4. TABLE‐ITEM assignment: a[b] = value
      else if ($1->type == tableitem_e) {
        // 4a) Write into the table slot:
        //     tablesetelem TABLEITEM INDEX VALUE
        emit(tablesetelem,
             $1->index,       // ARG1: the index
             rhs_evaluated,   // ARG2: the RHS value
             $1);             // RESULT: the table‐item expression

        // 4b) Read back exactly once for chaining:
        expr* assign_expr = emit_iftableitem($1);
        assign_expr->type = assignexpr_e;  // if you track that
        $$ = assign_expr;
      }
      // 5. Simple variable assignment: x = value
      else {
        // 5a) Store value into the var
        emit(assign,
             rhs_evaluated,  // ARG1: the RHS
             nullptr,
             $1);            // RESULT: the variable

        // 5b) Chain: copy the variable into a fresh temp
        expr* assign_expr = newexpr(assignexpr_e);
        expr* tmp         = newtemp();
        assign_expr->sym  = tmp->sym;
        emit(assign,
             $1,             // ARG1: the variable
             nullptr,
             assign_expr);   // RESULT: the new temp
        $$ = assign_expr;
      }
    }
  ;


        

logical_or_expr : logical_and_expr { $$ = $1; } // Base case
                | logical_or_expr OR logical_and_expr { // No M marker; $3 is logical_and_expr
                      // 1. Fully evaluate LHS ($1) to a boolean value in a temporary.
                      expr* lhs_bool_value = emit_bool($1);

                      // 2. Fully evaluate RHS ($3) to a boolean value in a temporary.
                      expr* rhs_bool_value = emit_bool($3);

                      // 3. Create a new temporary for the result of OR.
                      $$ = newtemp(); // Result of the 'or_' operation.

                      // 4. Emit the 'or_' operation.
                      emit(or_, lhs_bool_value, rhs_bool_value, $$);
                  }
                ;

logical_and_expr: equality_expr { $$ = $1; } // Base case
                | logical_and_expr AND equality_expr { // No M marker
                      // 1. Fully evaluate LHS ($1) to a boolean value in a temporary.
                      expr* lhs_bool_value = emit_bool($1);

                      // 2. Fully evaluate RHS ($3) to a boolean value in a temporary.
                      expr* rhs_bool_value = emit_bool($3);

                      // 3. Create a new temporary for the result of AND.
                      $$ = newtemp(); // Result of the 'and_' operation.

                      // 4. Emit the 'and_' operation.
                      //    emit(opcode, result, arg1, arg2) - C style
                      //    Your emit: emit(opcode, arg1_for_quad, arg2_for_quad, result_for_quad)
                      emit(and_, lhs_bool_value, rhs_bool_value, $$);
                  }
                ;

equality_expr : relational_expr             { $$ = $1; }
               | equality_expr EQUAL relational_expr    { // $1 == $3
                    expr* temp_res = newtemp();
                    // If $1 == $3 is true, jump to L_true (3 quads ahead: assignF, jump, assignT)
                    emit(if_eq, $1, $3, newexpr_constnum(nextquad() + 3));

                    // If false (fall through): temp_res = false
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);

                    // Jump to L_end (2 quads ahead: assignT, L_end itself)
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2));

                    // L_true: temp_res = true
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);

                    // L_end: (next instruction after the if-else-like structure)
                    $$ = temp_res;
                }
              | equality_expr NEQUAL relational_expr   {  
                    expr* temp_res = newtemp();
                    // If $1 != $3 is true, jump to L_true
                    emit(if_noteq, $1, $3, newexpr_constnum(nextquad() + 3));

                    // If false (fall through): temp_res = false
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);

                    // Jump to L_end
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2));

                    // L_true: temp_res = true
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);

                    // L_end:
                    $$ = temp_res; }
              ;

relational_expr : additive_expr               { $$ = $1; }
                | relational_expr LT additive_expr     { 
                    expr* temp_res = newtemp();
                    // If $1 < $3 is true, jump to L_true
                    emit(if_less, $1, $3, newexpr_constnum(nextquad() + 3));

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2)); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    $$ = temp_res; }
                | relational_expr LTE additive_expr    {  
                    expr* temp_res = newtemp();
                    // If $1 <= $3 is true, jump to L_true
                    emit(if_lesseq, $1, $3, newexpr_constnum(nextquad() + 3));

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2)); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    $$ = temp_res; }
                | relational_expr GT additive_expr     { 
                    expr* temp_res = newtemp();
                    // If $1 > $3 is true, jump to L_true
                    emit(if_greater, $1, $3, newexpr_constnum(nextquad() + 3));

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2)); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    $$ = temp_res; }
                | relational_expr GTE additive_expr    {  
                    expr* temp_res = newtemp();
                    // If $1 >= $3 is true, jump to L_true
                    emit(if_greatereq, $1, $3, newexpr_constnum(nextquad() + 3));

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit(jump, nullptr, nullptr, newexpr_constnum(nextquad() + 2)); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    $$ = temp_res; }
                ;

additive_expr
  : multiplicative_expr
      { $$ = $1; }
  | additive_expr PLUS multiplicative_expr
      {
         fprintf(stderr, "[DBG] add: $1=%p, $3=%p\n", (void*)$1, (void*)$3);
         if ($1) fprintf(stderr, "     $1->type=%d, $1->sym=%p\n", $1->type, (void*)($1->sym));
         if ($3) fprintf(stderr, "     $3->type=%d, $3->sym=%p\n", $3->type, (void*)($3->sym));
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
        emit(tablesetelem, $1->index, cur, $1);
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
        emit(tablesetelem, $1->index, cur, $1);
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
        emit(tablesetelem, $2->index, cur, $2);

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
        emit(tablesetelem, $2->index, cur, $2);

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


unary_expr
  
  : NOT unary_expr
    {
      // 1. Fully evaluate the operand ($2) to a boolean value in a temporary.
      expr* operand_bool_value = emit_bool($2);

      // 2. Create a new temporary for the result of NOT.
      $$ = newtemp(); // This will be var_e, result of the 'not_' operation.
                      // Lectures sometimes show boolexpr_e even for full eval,
                      // but a simple var_e holding true/false is fine.

      // 3. Emit the 'not_' operation.
      //    emit(opcode, result, arg1, arg2)
      //    Your emit: emit(opcode, arg1_for_quad, arg2_for_quad, result_for_quad)
      emit(not_, operand_bool_value, nullptr, $$);
    }

  /* unary minus */
  | MINUS unary_expr %prec UMINUS
    {
      expr* res = isTemp($2) ? $2 : newtemp();
      emit(uminus, $2, nullptr, res);
      $$ = newexpr(arithexpr_e);
      $$->sym = res->sym;
    }

  /* everything else */
  | term
    { $$ = $1; }
  ;

// Primary is the highest precedence, forms the base of expressions
primary       : lvalue                { $$ = $1; }
              | normal_call           { $$ = $1; }
              | method_call           { $$ = $1; }
              | objectdef             { $$ = $1; }
              | LP expr RP            { $$ = $2; }
              | LP funcdef RP         { $$ = $2; } // <<< ADD THIS RULE BACK
              | const                 { $$ = $1; }
              ;



 lvalue
   : IDENTIFIER
     {
       Symbol* sym = handlePlainIdentifier(symbolTable, *$1, yylineno);
       if (!sym) YYERROR;
       $$ = newexpr(var_e);
       $$->sym = sym;
     }
   | LOCAL IDENTIFIER
     {
       Symbol* sym = handleLocalIdentifier(symbolTable, *$2, yylineno);
       if (!sym) YYERROR;
       $$ = newexpr(var_e);
       $$->sym = sym;
     }
   | NS IDENTIFIER
     {
       Symbol* sym = handleGlobalIdentifier(symbolTable, *$2, yylineno);
       if (!sym) YYERROR;
       $$ = newexpr(var_e);
       $$->sym = sym;
     }

   /* left-recursive for both . and [] */
   | lvalue DOT IDENTIFIER
     {
       // flatten any prior table‐lookup
       expr* obj = flattenTableChain($1);
       // now build the “.IDENTIFIER” lookup
       $$ = newexpr(tableitem_e);
       $$->sym   = obj->sym;
       $$->index = newexpr_conststring(*$3);
     }
   | lvalue LB expr RB
     {
       // flatten the base
       expr* obj = flattenTableChain($1);
       // build the “[expr]” lookup
       $$ = newexpr(tableitem_e);
       $$->sym   = obj->sym;
       $$->index = $3;
     }
   ;


/*-------------------------*/
/* 2) normal function call */
/*-------------------------*/
normal_call
  : primary LP elist RP
    {
      expr* funcAddr = flattenTableChain($1);
      if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

      std::vector<expr*> args_to_emit_in_reverse;
      expr* current_arg = $3; // $3 is elist
      while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
      }
      for (auto it_arg = args_to_emit_in_reverse.rbegin(); it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
          // MODIFIED LINE:
          emit(param, nullptr, nullptr, *it_arg); // *it_arg (param value) now goes to quad.result
      }

      // emit(call, funcAddr, nullptr, nullptr); // OLD way for call
      emit(call, nullptr, nullptr, funcAddr);    // NEW way for call (funcAddr to quad.result)

      expr* result_temp = newtemp();
      // emit(getretval, nullptr, nullptr, result); // OLD: result (temp) to quad.result - This was already correct
      emit(getretval, nullptr, nullptr, result_temp); // result_temp (dest) still goes to quad.result
      $$ = result_temp;
    }
  ;

/*-------------------------*/
/* 3) method call (obj.method(...)) */
/*-------------------------*/
method_call
 : primary DD IDENTIFIER LP elist RP
     {
     expr* obj = flattenTableChain($1);
     expr* meth = newexpr(tableitem_e);
     meth->sym   = obj ? obj->sym : nullptr;
     meth->index = newexpr_conststring(*$3);
     expr* funcAddr = emit_iftableitem(meth);

     if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

     // Emit 'self' param first
     if(obj) emit(param, nullptr, nullptr, obj); // MODIFIED: 'self' param, obj now goes to quad.result

     std::vector<expr*> args_to_emit_in_reverse;
     expr* current_arg = $5; // $5 is elist
     while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
     }
     for (auto it_arg = args_to_emit_in_reverse.rbegin(); it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
         // MODIFIED LINE:
         emit(param, nullptr, nullptr, *it_arg); // *it_arg (param value) now goes to quad.result
     }

     // emit(call, funcAddr, nullptr, nullptr); // OLD way for call
     emit(call, nullptr, nullptr, funcAddr);    // NEW way for call (funcAddr to quad.result)

     expr* result_temp = newtemp();
     // emit(getretval, nullptr, nullptr, result); // OLD: result (temp) to quad.result - This was already correct
     emit(getretval, nullptr, nullptr, result_temp); // result_temp (dest) still goes to quad.result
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
          emit(tablesetelem, idx_expr, el, t);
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
       emit(tablesetelem, item->index, item, t);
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
         {
          std::cerr << "[DBG]  → block ENTER (new scope)  "
                    << "currscopeoffset=" << currscopeoffset()
                    << "  currscopespace=" << currscopespace()
                    << "\n";
           symbolTable.enterScope(false);
           
          std::cerr << "[DBG]  → block ENTERED  "
                    << "currscopeoffset=" << currscopeoffset()
                    << "  currscopespace=" << currscopespace()
                    << "\n";
         }
       stmt_list RAB
         {
          std::cerr << "[DBG]  ← block EXIT before pop  "
                    << "currscopeoffset=" << currscopeoffset()
                    << "  currscopespace=" << currscopespace()
                    << "\n";
           symbolTable.exitScope();
           
          std::cerr << "[DBG]  ← block EXITED  "
                    << "currscopeoffset=" << currscopeoffset()
                    << "  currscopespace=" << currscopespace()
                    << "\n";
           $$ = $3; 
         }
       ;

 funcdef : funcdef_head_named funcargs funcbody
                { 
                  Symbol* func_s = $1;
            std::cerr << "[DBG] entering funcdef tail for " 
             << func_s->name << "  currscopeoffset=" 
            << currscopeoffset() 
            << "  offsetStack.size=" << offsetStack.size()
             << "  isInFunction=" << contextTracker.isInFunction()
             << "\n";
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
                  emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                  patchlabel(func_s->aux_quad_val, nextquad());

                  expr* fe = newexpr(programfunc_e);
                  fe->sym = func_s;
                  $$ = fe;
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
                    resetcurrscopeoffset(prevOffset);         // matches quads.cpp API :contentReference[oaicite:0]{index=0}
                    // 3) When you next re-enter LOCAL space, zero its counter:
                    resetfunctionlocaloffset();  
                    exitscopespace();
                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);
                    unsigned func_end_quad = nextquad(); // Quad where FUNCEND will be emitted
                    backpatch(func_s->returnExitList, func_end_quad); // Patch all returns to jump HERE
                    delete func_s->returnExitList; func_s->returnExitList = nullptr; // Clean up
                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    $$ = fe;
                }
              ;

// Intermediate rule for the head of a NAMED function definition
funcdef_head_named : FUNCTION IDENTIFIER
    {
        unsigned jump_over_body = nextquad();
        emit(jump, nullptr, nullptr, nullptr);

        // 2. Register the function symbol & enter its scope
        Symbol* func_sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
        std::cerr << "[DBG] right before HEAD enterscopespace: "
              << "currscopespace=" << currscopespace()
             << "\n";
        if (!func_sym) YYERROR;
            std::cerr << "[DBG] entered named head for <" << *$2
              << ">  currscopeoffset=" << currscopeoffset()
              << "  offsetStack.size=" << offsetStack.size()
              << "\n";
        func_sym->returnExitList = nullptr; 
        contextTracker.enterFunction(func_sym);
        offsetStack.push_back(currscopeoffset());
        enterscopespace();            /* now in formal‐arg space */
        resetformalargoffset(); 
           std::cerr << "[DBG] after head: currscopeoffset=" << currscopeoffset()
              << "  offsetStack.top=" << offsetStack.back()
              << "\n";

        func_sym->aux_quad_val = jump_over_body;

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        $$ = func_sym; // The semantic value of funcdef_head_named is the Symbol*
    }
    ;

// Intermediate rule for the head of an ANONYMOUS function definition
funcdef_head_anon : FUNCTION
    {
        unsigned jump_over_body = nextquad();
        emit(jump, nullptr, nullptr, nullptr);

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

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        $$ = func_sym; // The semantic value of funcdef_head_anon is the Symbol*
    }
    ;

    funcargs
  : LP idlist RP
    {
          std::cerr << "[DBG] in funcargs: before enterscopespace, currscopeoffset="
            << currscopeoffset() << "\n";
      enterscopespace();           /* now in LOCAL space for locals */
      resetfunctionlocaloffset(); /* start locals offset at 0 */
          std::cerr << "[DBG] in funcargs: after enterscopespace, currscopeoffset="
              << currscopeoffset() << "\n";
    }
  ;

funcbody
   : block
     {
          std::cerr << "[DBG] in funcbody: currscopeoffset=" 
            << currscopeoffset() << "\n"
              << "  currscopespace=" << currscopespace()
                << "\n";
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


// NEW approach for ifstmt (without a separate ifprefix rule shown here for simplicity):
// You might need these helper non-terminals, similar to C parser.txt
ifprefix : IF LP expr RP {
             expr* condition_value = emit_bool($3); // $3 is the condition expr
             // Emit: if_eq condition_value, true, (target for THEN part)
             // Target for THEN part is nextquad() + 2 (to skip the JUMP for the FALSE case)
             emit(if_eq, condition_value, newexpr_constbool(true), newexpr_constnum(nextquad() + 2));

             // Emit: jump ??? (this is the jump if condition is FALSE)
             // Store the quad number of THIS jump instruction. This is the semantic value of ifprefix.
             $$ = nextquad(); // $$ is now unsigned int
             emit(jump, nullptr, nullptr, nullptr); // Placeholder target, will be patched
         }
         ;

elseprefix : ELSE {
              // This jump is for skipping the ELSE block if the THEN block was executed.
              // No, this jump is executed AFTER the THEN block, to skip over the ELSE block.
              // Store the quad number of THIS jump instruction.
              $$ = nextquad(); // $$ is now unsigned int
              emit(jump, nullptr, nullptr, nullptr); // Placeholder target, will be patched
          }
          ;

ifstmt: ifprefix stmt { // if (expr) stmt1
          // $1 is the 'unsigned int' quad number of the "false_case_jump" from ifprefix.
          // $2 is stmt1 (the "then" part, an exprVal).

          // Patch the "false_case_jump" to jump to the instruction AFTER stmt1.
          patchlabel($1, nextquad());

          // If 'ifstmt' needs to propagate a nextlist (e.g. from $2):
          $$ = $2; // Pass through stmt's properties (like nextlist)
                  // If $2 (stmt) correctly sets its nextlist to nullptr when it's self-contained.
                  // Or, if ifstmt has no further role in control flow lists:
          // $$ = newexpr(nil_e);
          // $$->nextlist = nullptr;
        }
      | ifprefix stmt elseprefix stmt { // if (expr) stmt1 else stmt2
          // $1 is the 'unsigned int' "false_case_jump_quad" from ifprefix.
          // $2 is stmt1 (the "then" part, an exprVal).
          // $3 is the 'unsigned int' "skip_else_block_jump_quad" from elseprefix.
          // $4 is stmt2 (the "else" part, an exprVal).

          // Patch "false_case_jump" ($1) to target the start of the ELSE part.
          // The ELSE part (stmt2) starts immediately after the skip_else_block_jump_quad ($3).
          patchlabel($1, $3 + 1);

          // Patch "skip_else_block_jump_quad" ($3) to target instruction AFTER stmt2.
          patchlabel($3, nextquad());

          // Determine the nextlist for the entire if-else.
          // For full evaluation, typically the jumps are resolved.
          // If stmt1 or stmt2 could break/return, those are handled internally.
          // Fall-through from stmt2 is the natural continuation.
          $$ = $4; // Pass through stmt2's properties.
                   // Or more simply if no complex list propagation:
          // $$ = newexpr(nil_e);
          // $$->nextlist = nullptr;
        }
      ;
whilestart: WHILE {
              contextTracker.enterLoop();
              $$ = nextquad(); // $$ ($1) = L_COND_START: Quad address BEFORE condition evaluation
            }
            ;

while_condition_test : LP expr RP {
                           // $2 is the condition expr
                           expr* condition_value = emit_bool($2); // Fully evaluate condition to _tX

                           // If condition_value is true, we fall through to the body.
                           // If condition_value is false, we jump past the body.
                           // Emit: IF_EQ condition_value, false, JUMP L_LOOP_END
                           // (or IF_NEQ condition_value, true, JUMP L_LOOP_END)
                           $$ = nextquad(); // This will be the quad of the JUMP if condition is false
                           emit(if_eq, condition_value, newexpr_constbool(false), /* Target unknown yet */ nullptr);
                       }
                       ;

whilestmt   : whilestart LP expr RP M stmt {
                unsigned condition_start_label = $1;
                expr* condition_expr_raw = $3;
                unsigned body_start_label = $5;
                expr* body_stmt_details = $6;

                expr* condition_as_boolexpr;
                if (condition_expr_raw->type == boolexpr_e) { // Already has lists
                    condition_as_boolexpr = condition_expr_raw;
                } else { // Needs to be converted to short-circuit form
                    condition_as_boolexpr = make_bool(condition_expr_raw);
                }
                // Quads for condition_as_boolexpr (e.g. its if_eq/jump from make_bool) are now emitted.

                backpatch(condition_as_boolexpr->truelist, body_start_label);

                emit(jump, nullptr, nullptr, newexpr_constnum(condition_start_label)); // Loop back

                unsigned loop_exit_label = nextquad();
                backpatch(condition_as_boolexpr->falselist, loop_exit_label);

                if (body_stmt_details) {
                    backpatch(body_stmt_details->breaklist, loop_exit_label);
                    backpatch(body_stmt_details->continuelist, condition_start_label);
                    // Important: Clean up lists from body_stmt_details if they are dynamically allocated
                    // and not automatically handled by exprVal destructor (if any)
                    delete body_stmt_details->breaklist; body_stmt_details->breaklist = nullptr;
                    delete body_stmt_details->continuelist; body_stmt_details->continuelist = nullptr;
                }
                // Clean up lists from condition_as_boolexpr if make_bool created new ones
                if (condition_as_boolexpr != condition_expr_raw) {
                    delete condition_as_boolexpr->truelist;
                    delete condition_as_boolexpr->falselist;
                    // delete condition_as_boolexpr; // If make_bool always returns a new expr
                }


                $$ = newexpr(nil_e);
                $$->nextlist = nullptr; // Loop has handled its own exit.
                contextTracker.exitLoop();
            }
            ;

            
/* forprefix: record where the test lives, emit a single if_eq */
forprefix
   : FOR LP elist SEMI M expr SEMI
     {
       ForPrefixInfo* info = new ForPrefixInfo();
       info->cond_start_label = $5;

       // Simple approach like the lecture - just emit one if_eq
       unsigned jump_if_true = nextquad();
       emit(if_eq, $6, newexpr_constbool(true), nullptr);
       
       // Create lists with just this one jump
       info->true_list = newlist(jump_if_true);
       info->false_list = nullptr; // Will be handled by N1
       
       $$ = info;
     }

/* forstmt: N1=false-exit, N2=loop-back, N3=closure */
 forstmt
   : forprefix 
     N           /* N1: placeholder for "false‐exit" - but not needed with make_bool */
     elist RP
     N           /* N2: jump‐back into body */
     stmt
     N           /* N3: closure jump back to update */
     {
       unsigned N1 = $2;
       unsigned N2 = $5;
       unsigned N3 = $7;
       ForPrefixInfo* prefix = $1;

       /* 1) true‐branch → start of body = (N2 + 1) */
       backpatch(prefix->true_list, N2 + 1);

       /* 2) false‐exit → nextquad() (fall‐through past loop) */
       /* Add this missing line: */
       backpatch(prefix->false_list, nextquad());
       
       /* The N1 jump is redundant when using make_bool, but we still need to patch it
          to avoid unpatched jumps. Point it to the same place as false_list: */
       patchlabel(N1, nextquad());

       /* 3) loop‐back → re‐evaluate at cond_start_label (M) */
       patchlabel(N2, prefix->cond_start_label);

       /* 4) closure → after the false‐exit quad (N1 + 1) */
       patchlabel(N3, N1 + 1);

       /* 5) break/continue inside the body */
       if ($6) {
         backpatch($6->breaklist,    nextquad());
         backpatch($6->continuelist, N1 + 1);
       }

       /* clean up */
       delete prefix->true_list;
       delete prefix->false_list;
       delete prefix;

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
      emit(jump, nullptr, nullptr, nullptr); // Placeholder target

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
      emit(jump, nullptr, nullptr, nullptr);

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
        emit(jump, nullptr, nullptr, nullptr); // Emit placeholder jump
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