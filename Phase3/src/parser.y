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


%type <exprVal> expr primary normal_call method_call lvalue funcdef member const whilecond
%type <exprVal> stmt stmt_list block ifstmt whilestmt forstmt returnstmt objectdef
%type <quad> whilestart 
%type <quad> M

%type <exprVal> table_initializers      // For contents like [1, 2, 3]
%type <exprVal> assign_expr_val
%type <exprVal> indexed_initializers  // For contents like [{key:val}, ...]
%type <exprVal> single_indexed_init   // For one {key:val}
%type <exprVal> expr_list
%type <exprVal> elist
%type <sym> funcdef_head_named;
%type <sym> funcdef_head_anon;
%type <exprVal> function_body;
%type <exprVal> logical_or_expr
%type <exprVal> logical_and_expr
%type <exprVal> equality_expr
%type <exprVal> relational_expr
%type <exprVal> additive_expr
%type <exprVal> multiplicative_expr
%type <exprVal> unary_expr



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

assign_expr_val : lvalue ASSIGN expr // RHS is a full 'expr' for chaining x = y = z
                { // Your full corrected assignexpr action
                    if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
                    expr* rhs_evaluated = $3;
                    if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
                        rhs_evaluated = emit_bool(rhs_evaluated);
                    }

                    if (!$1) { yyerror("LHS of assignment is null"); $$ = nullptr; }
                    else if ($1->type == tableitem_e) {
                        if ($1->index && rhs_evaluated) emit(tablesetelem, $1->index, rhs_evaluated, $1);
                        else if (!$1->index) yyerror("Table item assignment missing index");
                        else if (!rhs_evaluated) yyerror("RHS of table item assignment is null");

                        expr* chain_temp_for_table_assign = newtemp();
                        if (rhs_evaluated && chain_temp_for_table_assign) {
                            emit(assign, rhs_evaluated, nullptr, chain_temp_for_table_assign);
                        } else if (!chain_temp_for_table_assign) { YYERROR; /* newtemp failed */ }
                        $$ = chain_temp_for_table_assign;

                    } else { // Simple variable
                        if (rhs_evaluated) emit(assign, rhs_evaluated, nullptr, $1);
                        else yyerror("RHS of assignment is null");

                        expr* chain_temp = newtemp();
                        if (chain_temp && $1) emit(assign, $1, nullptr, chain_temp);
                        else if (!chain_temp) { YYERROR; /* newtemp failed */ }
                        $$ = chain_temp;
                    }
                }
              ;
              // No "| logical_or_expr" here.

logical_or_expr : logical_and_expr             { $$ = $1; }
                | logical_or_expr OR M logical_and_expr
                  {
                      expr* lhs_eval = ($1 && $1->type == boolexpr_e ? $1 : make_bool($1));
                      expr* rhs_eval = ($4 && $4->type == boolexpr_e ? $4 : make_bool($4));

                      if (!lhs_eval || !rhs_eval) { yyerror("Invalid operands for OR"); $$ = nullptr; }
                      else {
                          backpatch(lhs_eval->falselist, $3);
                          $$ = newexpr(boolexpr_e);
                          $$->truelist  = merge(lhs_eval->truelist, rhs_eval->truelist);
                          $$->falselist = rhs_eval->falselist;
                          if (rhs_eval != $4 && rhs_eval) { if(rhs_eval->falselist) delete rhs_eval->falselist; /* free_expr(rhs_eval); */ }
                          else if (rhs_eval) { rhs_eval->falselist = nullptr; }
                          if (lhs_eval != $1 && lhs_eval) { /* if make_bool created new, manage its original lists/node */ }
                      }
                  }
                ;

logical_and_expr: equality_expr              { $$ = $1; }
                | logical_and_expr AND M equality_expr
                  {
                      expr* lhs_eval = ($1 && $1->type == boolexpr_e ? $1 : make_bool($1));
                      expr* rhs_eval = ($4 && $4->type == boolexpr_e ? $4 : make_bool($4));

                      if (!lhs_eval || !rhs_eval) { yyerror("Invalid operands for AND"); $$ = nullptr; }
                      else {
                          backpatch(lhs_eval->truelist, $3);
                          $$ = newexpr(boolexpr_e);
                          $$->truelist  = rhs_eval->truelist;
                          $$->falselist = merge(lhs_eval->falselist, rhs_eval->falselist);
                          if (rhs_eval != $4 && rhs_eval) { if(rhs_eval->truelist) delete rhs_eval->truelist; /* free_expr(rhs_eval); */ }
                          else if (rhs_eval) { rhs_eval->truelist = nullptr; }
                          if (lhs_eval != $1 && lhs_eval) { /* manage lhs_eval */ }
                      }
                  }
                ;

equality_expr : relational_expr             { $$ = $1; }
              | equality_expr EQUAL relational_expr    { $$ = emit_relop($1, $3, if_eq); }
              | equality_expr NEQUAL relational_expr   { $$ = emit_relop($1, $3, if_noteq); }
              ;

relational_expr : additive_expr               { $$ = $1; }
                | relational_expr LT additive_expr     { $$ = emit_relop($1, $3, if_less); }
                | relational_expr LTE additive_expr    { $$ = emit_relop($1, $3, if_lesseq); }
                | relational_expr GT additive_expr     { $$ = emit_relop($1, $3, if_greater); }
                | relational_expr GTE additive_expr    { $$ = emit_relop($1, $3, if_greatereq); }
                ;

additive_expr : multiplicative_expr         { $$ = $1; }
              | additive_expr PLUS multiplicative_expr
                { // Your existing action for PLUS
                    expr* res = isTemp($1) ? $1 : newtemp();
                    emit(add,  $1, $3, res);
                    $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                }
              | additive_expr MINUS multiplicative_expr
                { // Your existing action for MINUS
                    expr* res = isTemp($1) ? $1 : newtemp();
                    emit(sub,  $1, $3, res);
                    $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                }
              ;

multiplicative_expr : unary_expr { $$ = $1; }
                    | multiplicative_expr MULTI unary_expr
                      { // Your existing action for MULTI
                          expr* res = isTemp($1) ? $1 : newtemp();
                          emit(mul,  $1, $3, res);
                          $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                      }
                    | multiplicative_expr DIV unary_expr
                      { // Your existing action for DIV
                          expr* res = isTemp($1) ? $1 : newtemp();
                          emit(divi, $1, $3, res);
                          $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                      }
                    | multiplicative_expr MOD unary_expr
                      { // Your existing action for MOD
                          expr* res = isTemp($1) ? $1 : newtemp();
                          emit(mod,  $1, $3, res);
                          $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                      }
                    ;

unary_expr    : primary         { 
                                  if ($1 && $1->type == tableitem_e) {
                                      // Ensure $1 itself is not null before accessing type
                                      $$ = emit_iftableitem($1);
                                  } else {
                                      $$ = $1;
                                  } }
              | NOT unary_expr
                { // Your existing action for NOT, ensure operand is boolean
                    expr* operand_raw = $2;
                    expr* operand_bool = (operand_raw && operand_raw->type == boolexpr_e) ? operand_raw : make_bool(operand_raw);

                    if (!operand_bool) { yyerror("Invalid operand for NOT"); $$ = nullptr; }
                    else {
                        $$ = newexpr(boolexpr_e);
                        $$->truelist  = operand_bool->falselist;
                        $$->falselist = operand_bool->truelist;
                        // Manage memory of operand_bool's lists and node if it was created by make_bool
                        if (operand_bool != operand_raw && operand_bool) {
                           if(operand_bool->truelist) delete operand_bool->truelist; operand_bool->truelist = nullptr;
                           if(operand_bool->falselist) delete operand_bool->falselist; operand_bool->falselist = nullptr;
                           delete operand_bool;
                        } else if (operand_bool) { // operand_bool was operand_raw
                           operand_bool->truelist = nullptr; operand_bool->falselist = nullptr; // $$ took ownership
                        }
                    }
                }
              | MINUS unary_expr %prec UMINUS
                { // Your existing action for UMINUS
                    expr* res = isTemp($2) ? $2 : newtemp();
                    emit(uminus, $2, nullptr, res);
                    $$ = newexpr(arithexpr_e); if(res) $$->sym = res->sym; else $$->sym = nullptr;
                }
              | INC lvalue
                { // Your existing action for ++lvalue
                    if (!checkAssignable(symbolTable, $2->sym, yylineno)) YYERROR;
                    if ($2 && $2->type == tableitem_e) {
                        expr* old = emit_iftableitem($2); expr* one = newexpr_constnum(1);
                        expr* added = newtemp(); emit(add, old, one, added);
                        if($2->index) emit(tablesetelem, $2->index, added, $2);
                        $$ = emit_iftableitem($2);
                    } else if ($2) {
                        expr* one = newexpr_constnum(1); expr* tmp = newtemp();
                        emit(add, $2, one, tmp); emit(assign, tmp, nullptr, $2);
                        $$ = $2;
                    } else { YYERROR; $$ = nullptr; }
                }
              | lvalue INC
                { // Your existing action for lvalue++
                    if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;
                    $$ = newexpr(var_e); // $$ will hold the original value
                    if ($1 && $1->sym) $$->sym = newtemp()->sym; // Give $$ its own temporary storage symbol
                    else { $$->sym = nullptr; YYERROR; }


                    if ($1 && $1->type == tableitem_e) {
                        expr* old_val_temp = emit_iftableitem($1); // Get current value of table item
                        if ($$) emit(assign, old_val_temp, nullptr, $$); // Store original value in $$'s temp

                        expr* one = newexpr_constnum(1); expr* added = newtemp();
                        emit(add, old_val_temp, one, added); // Increment
                        if($1->index) emit(tablesetelem, $1->index, added, $1); // Store back
                    } else if ($1) {
                        if ($$) emit(assign, $1, nullptr, $$); // Store original value of $1 in $$'s temp

                        expr* one = newexpr_constnum(1); expr* tmp_incremented = newtemp();
                        emit(add, $1, one, tmp_incremented); // Increment $1
                        emit(assign, tmp_incremented, nullptr, $1); // Store back into $1
                    } else { YYERROR; if($$)delete $$; $$ = nullptr; }
                }
              | DEC lvalue      { /* Your INC lvalue action, but with SUB */ }
              | lvalue DEC      { /* Your lvalue INC action, but with SUB */ }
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
/* 
  | factor               { $$ = $1; }
  ;

factor      : LP expr RP
            {
                /* just unwrap the expr inside the () */
                /* $$ = $2;
                } */

            /* everything else that can be a factor */
           /* | primary
                {
                if ($1->type == tableitem_e) {
                    $$ = emit_iftableitem($1);
                } else {
                    $$ = $1;
                }
                }
            ;
 */


/* 
primary
  : lvalue                { $$ = $1; }
  | normal_call           { $$ = $1; }
  | method_call           { $$ = $1; }
  | objectdef             { $$ = $1; }
  | LP funcdef RP         { $$ = $2; }
  | const                 { $$ = $1; }
  ;
 */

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
     // flatten any prior table‐lookup
     expr* obj = flattenTableChain($1);
     // now build the “.IDENTIFIER” lookup
     $$ = newexpr(tableitem_e);
     $$->sym   = obj->sym;
     $$->index = newexpr_conststring(*$3);
   }
 | member DOT IDENTIFIER {
     expr* obj = flattenTableChain($1);
     $$ = newexpr(tableitem_e);
     $$->sym   = obj->sym;
     $$->index = newexpr_conststring(*$3);
   }
 | lvalue LB expr RB {
     expr* obj = flattenTableChain($1);
     $$ = newexpr(tableitem_e);
     $$->sym   = obj->sym;
     $$->index = $3;
   }
 | member LB expr RB {
     expr* obj = flattenTableChain($1);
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
      if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR; // Added null check for funcAddr

      // $3 is expr* elist_head = $3; (head of the argument list)
      std::vector<expr*> args_to_emit_in_reverse;
      expr* current_arg = $3;
      while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist; // Iterate using nextlist cast to expr*
      }
      for (auto it = args_to_emit_in_reverse.rbegin(); it != args_to_emit_in_reverse.rend(); ++it) {
          emit(param, *it, nullptr, nullptr);
      }
      // if ($3) { /* TODO: recursively delete the expr nodes in the elist if they were temp and only for this list */ }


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
     expr* obj = flattenTableChain($1);
     expr* meth = newexpr(tableitem_e);
     meth->sym   = obj ? obj->sym : nullptr; // Handle obj being null
     meth->index = newexpr_conststring(*$3);
     expr* funcAddr = emit_iftableitem(meth);

     if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

     // Emit 'self' param first
     if(obj) emit(param, obj, nullptr, nullptr); // Pass the original object instance

     // Iterate over the argument list from elist ($5) and emit params
     std::vector<expr*> args_to_emit_in_reverse;
     expr* current_arg = $5; // $5 is the head of the arg list from elist
     while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist; // Iterate using nextlist cast to expr*
     }
     for (auto it = args_to_emit_in_reverse.rbegin(); it != args_to_emit_in_reverse.rend(); ++it) {
         emit(param, *it, nullptr, nullptr);
     }
     // if ($5) { /* TODO: cleanup elist expr nodes */ }


     emit(call, funcAddr, nullptr, nullptr);
     expr* result = newtemp();
     emit(getretval, nullptr, nullptr, result);
     $$ = result;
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
objectdef     : LB RB { // Empty table: []
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);
                    $$ = t;
                }
                | LB table_initializers RB { // For [elem1, elem2, ...]
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);

                    expr* current_element_expr = $2; // $2 is head from table_initializers
                    unsigned int table_idx = 0;
                    while (current_element_expr) {
                        expr* value_to_set = current_element_expr;
                        if (value_to_set && value_to_set->type == boolexpr_e) {
                            value_to_set = emit_bool(value_to_set);
                        }
                        expr* index_expr = newexpr_constnum(static_cast<double>(table_idx++));
                        emit(tablesetelem, index_expr, value_to_set, t);
                        current_element_expr = (expr*)current_element_expr->nextlist; // Use nextlist (cast)
                    }
                    // if ($2) { /* TODO: cleanup table_initializers expr nodes if temporary */ }
                    $$ = t;
                }
                | LB indexed_initializers RB { // For [{key:val}, {key:val}, ...]
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);

                    expr* current_item_expr = $2; // $2 is head from indexed_initializers
                    while (current_item_expr) {
                        expr* key_to_set = current_item_expr->index;
                        expr* value_to_set = current_item_expr;

                        if (key_to_set && key_to_set->type == boolexpr_e) key_to_set = emit_bool(key_to_set);
                        if (value_to_set && value_to_set->type == boolexpr_e) value_to_set = emit_bool(value_to_set);

                        emit(tablesetelem, key_to_set, value_to_set, t);
                        current_item_expr = (expr*)current_item_expr->nextlist; // Use nextlist (cast)
                    }
                    // if ($2) { /* TODO: cleanup indexed_initializers expr nodes if temporary */ }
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
              : single_indexed_init {
                    $$ = $1;
                    if ($$) ((expr*)$$) ->nextlist = nullptr; // Cast
                }
              | indexed_initializers COMMA single_indexed_init {
                    if ($1) {
                        expr* head = $1;
                        while( ((expr*)head)->nextlist != nullptr) {       // Cast
                            head = (expr*)((expr*)head)->nextlist;      // Cast
                        }
                        ((expr*)head)->nextlist = (quad_list*)$3;          // Cast
                    }
                    if ($3) ((expr*)$3)->nextlist = nullptr;              // Cast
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

funcdef       : funcdef_head_named LP idlist RP function_body
                { // Final action for named function
                    // $1 is the Symbol* from funcdef_head_named
                    // $2 is the jump quad from funcdef_head_named (if we made funcdef_head_named return a struct)
                    // Let's assume funcdef_head_named just sets $1 (Symbol*) and we retrieve jump from $1->aux_quad_val

                    Symbol* func_s = $1; // $1 is funcdef_head_named's $$

                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);

                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    $$ = fe;
                }
              | funcdef_head_anon LP idlist RP function_body
                { // Final action for anonymous function
                    Symbol* func_s = $1; // $1 is funcdef_head_anon's $$

                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);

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
        unsigned int jump_over_body_quad = nextquad();
        emit(jump, nullptr, nullptr, nullptr); // Placeholder jump

        Symbol* func_sym = handleFunctionDefinition(symbolTable, *$2, yylineno);
        if (!func_sym) YYERROR;
        contextTracker.enterFunction();

        func_sym->aux_quad_val = jump_over_body_quad; // Store jump quad in the symbol

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        $$ = func_sym; // The semantic value of funcdef_head_named is the Symbol*
    }
    ;

// Intermediate rule for the head of an ANONYMOUS function definition
funcdef_head_anon : FUNCTION
    {
        unsigned int jump_over_body_quad = nextquad();
        emit(jump, nullptr, nullptr, nullptr);

        static int anonCount = 0;
        char tmpname_buffer[32];
        sprintf(tmpname_buffer, "$%d", anonCount++);
        Symbol* func_sym = handleFunctionDefinition(symbolTable, std::string(tmpname_buffer), yylineno);
        if (!func_sym) YYERROR;
        contextTracker.enterFunction();

        func_sym->aux_quad_val = jump_over_body_quad; // Store jump quad

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        $$ = func_sym; // The semantic value of funcdef_head_anon is the Symbol*
    }
    ;

function_body : LAB stmt_list RAB
                {
                    // $$ for function_body might be $2 (stmt_list's value) if needed,
                    // but funcdef doesn't use function_body's value directly here.
                    // For simplicity, if function_body doesn't need to return a value
                    // that funcdef uses, you can omit $$ = ... or assign a dummy exprVal.
                    // If stmt_list has type exprVal:
                    $$ = $2;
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
// ifprefix (if you use it) or directly in ifstmt
// OLD ifprefix:
// ifprefix: IF LP expr RP { emit(if_eq, ..., make_bool($3), ...); ... }

// NEW approach for ifstmt (without a separate ifprefix rule shown here for simplicity):
ifstmt : IF LP expr RP M stmt %prec LOWER_THAN_ELSE { // if (expr) stmt
            // $3 is condition_expr*
            // $5 (M) is stmt_start_label
            // $6 is stmt_expr*

            backpatch($3->truelist, $5); // If condition true, jump to stmt start
            $$ = newexpr(nil_e);
            // Nextlist for if-stmt is merger of condition's falselist (skip stmt)
            // and stmt's nextlist (fall through after stmt).
            $$->nextlist = merge($3->falselist, $6->nextlist);
         }
       | IF LP expr RP M stmt ELSE M stmt { // if (expr) stmt1 else stmt2
            // $3 is condition_expr*
            // $5 (first M) is stmt1_start_label
            // $6 is stmt1_expr*
            // $8 (second M) is stmt2_start_label
            // $9 is stmt2_expr*

            backpatch($3->truelist, $5);  // If condition true, jump to stmt1 start
            backpatch($3->falselist, $8); // If condition false, jump to stmt2 start

            // After stmt1 executes, it needs to jump *past* stmt2.
            // Create a jump quad after stmt1.
            // This jump's target will be nextquad() *after* stmt2 has been processed.
            // This requires $6->nextlist to be a jump to after stmt2.
            // It's often easier: stmt1's natural nextlist should be empty for this structure,
            // and we emit an explicit jump.
            // quad_list* jump_past_else = newlist(nextquad());
            emit(jump, nullptr, nullptr, nullptr); // Placeholder jump after stmt1

            // The overall nextlist for the if-else is the merger of:
            //  1. The jump_past_else (which is stmt1's effective next)
            //  2. stmt2's own nextlist
            // This needs $6 to contribute its nextlist to jump_past_else if it has fall-through logic,
            // or simply, backpatch($6->nextlist, $M_after_stmt2) then merge.

            // Simpler:
            // The nextlist for the if-else statement is formed by merging the
            // nextlists of stmt1 and stmt2. We also need a jump from the end of stmt1
            // to the end of the entire if-else statement.
            $$ = newexpr(nil_e);
            quad_list* stmt1_exit_jump = newlist(nextquad()); // placeholder after stmt1 if no explicit nextlist
            emit(jump, nullptr, nullptr, nullptr);
            backpatch($6->nextlist, stmt1_exit_jump->front()); // If stmt1 has next, make it this jump

            $$->nextlist = merge(stmt1_exit_jump, $9->nextlist);
            // The target for stmt1_exit_jump and any fall-through from stmt2 will be patched by the rule consuming the ifstmt.
            // No, actually, the jump target for stmt1_exit_jump is nextquad() *after* the current if-else.
            // And the nextlist from $9 is also this.
            // So, they are merged and passed up.
            // Let's be more explicit as per Dragon Book:
            // S -> if E then M1 S1 N else M2 S2
            // E.true = M1.quad
            // E.false = M2.quad
            // S.nextlist = merge(S1.nextlist, N.nextlist, S2.nextlist)
            // N.nextlist = newlist(nextquad); emit(jump goto _)

            // Your M rule: M: { $$ = nextquad(); };
            // N rule (for jump after stmt1): N: { $$ = newlist(nextquad()); emit(jump,_,_,_); };
            // You don't have an N rule. Let's inline it.

            // After stmt1 ($6), we need to jump past stmt2.
            // The target of this jump is whatever comes after the entire if-else.
            // This jump instruction itself becomes part of the overall nextlist for the if-else.
            backpatch($6->nextlist, nextquad()); // If stmt1 falls through, it falls to this jump
            quad_list* skip_else_jump = newlist(nextquad());
            emit(jump, nullptr, nullptr, nullptr); // This jump skips stmt2

            // The nextlist for the entire if-else is the merge of:
            // 1. The jump that skips the else part (skip_else_jump)
            // 2. The nextlist from the else part (stmt2, $9->nextlist)
            $$->nextlist = merge(skip_else_jump, $9->nextlist);
       }
       ;
       
// whilestart remains the same:
whilestart: WHILE { contextTracker.enterLoop(); $<quad>1 = nextquad(); /* This is loop_condition_start_label */ } ;

// whilecond now does NOT emit_bool, it just passes the condition expr
whilecond : LP expr RP
    {
        // $2 is the expr* for the entire condition, which should be the $$ from the OR rule
        std::cout << "\n--- WHILECOND RULE ---" << std::endl;
        std::cout << "  Condition expr ($2) received at address: " << static_cast<void*>($2) << std::endl;
        if ($2) {
            print_quad_list_with_addr_for_debug("    $2->truelist: ", $2->truelist);
            print_quad_list_with_addr_for_debug("    $2->falselist: ", $2->falselist);
        } else {
            std::cout << "    $2 (condition expr) is NULL" << std::endl;
        }
        $$ = $2; // Pass the condition expr through
        std::cout << "--- END WHILECOND RULE ---" << std::endl;
    }
    ;

whilestmt : whilestart whilecond M stmt {
    // $1 = loop_condition_start_label
    // $2 = condition_expr* from whilecond
    // $3 = M_body_start_label
    // $4 = stmt_expr*

    std::cout << "\n--- WHILESTMT RULE ---" << std::endl;
    std::cout << "  whilestart_quad ($1): " << $1 << std::endl;
    std::cout << "  Condition expr ($2) received at address: " << static_cast<void*>($2) << std::endl;

    expr* cond_to_use = $2; // No need for make_bool here if bool_operand already did it.
                            // If $2 comes directly from 'expr', then make_bool here is safer.
                            // Given your whilecond is `LP expr RP`, $2 is the raw expr. So make_bool is needed.
    if ($2 && $2->type != boolexpr_e) { // Check if $2 itself needs conversion
        std::cout << "  WHILESTMT: $2 was not boolexpr_e, calling make_bool." << std::endl;
        cond_to_use = make_bool($2);
    } else if (!$2) {
        std::cout << "  WHILESTMT: $2 (condition expr) is NULL. Creating dummy." << std::endl;
        cond_to_use = newexpr(boolexpr_e); // Avoid crash, but this is an error state
        cond_to_use->falselist = newlist(nextquad()); // Make it always false by default
        emit(jump, nullptr, nullptr, nullptr);
    }


    std::cout << "  Final condition expr (cond_to_use) to backpatch at address: " << static_cast<void*>(cond_to_use) << std::endl;
    print_quad_list_with_addr_for_debug("    cond_to_use->truelist: ", cond_to_use ? cond_to_use->truelist : nullptr);
    print_quad_list_with_addr_for_debug("    cond_to_use->falselist: ", cond_to_use ? cond_to_use->falselist : nullptr);
    std::cout << "  M_body_start_quad ($3): " << $3 << std::endl;


    backpatch(cond_to_use ? cond_to_use->truelist : nullptr, $3);
    // ... (rest of whilestmt as before) ...
    backpatch($4 ? $4->nextlist : nullptr, $1);
    backpatch($4 ? $4->continuelist : nullptr, $1);
    emit(jump, nullptr, nullptr, newexpr_constnum($1));

    $$ = newexpr(nil_e);
    $$->nextlist = cond_to_use ? cond_to_use->falselist : new quad_list();
    if(cond_to_use && cond_to_use != $2) { // If make_bool created a new expr
        if(cond_to_use->falselist) cond_to_use->falselist = nullptr; // We took ownership
        // delete cond_to_use->truelist; // It was patched, contents are "used"
        // free_expr(cond_to_use); // Delete the temporary expr made by make_bool
    } else if (cond_to_use) { // cond_to_use was $2
        if(cond_to_use->falselist) cond_to_use->falselist = nullptr;
    }


    $$->nextlist = merge($$->nextlist, $4 ? $4->breaklist : nullptr);
    print_quad_list_with_addr_for_debug("  WHILESTMT $$->nextlist (for exit): ", $$->nextlist);
    std::cout << "--- END WHILESTMT RULE ---" << std::endl;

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