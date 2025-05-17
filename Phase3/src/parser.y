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

%type <exprVal> table_initializers      // For contents like [1, 2, 3]
%type <exprVal> indexed_initializers  // For contents like [{key:val}, ...]
%type <exprVal> single_indexed_init   // For one {key:val}
%type <exprVal> expr_list
%type <exprVal> elist
%type <sym> funcdef_head_named;
%type <sym> funcdef_head_anon;
%type <exprVal> function_body;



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
      if (R->truelist) $$->truelist = new quad_list(*(R->truelist)); 
      else $$->truelist = new quad_list(); // Or nullptr if that's valid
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
      quad_list* merged_true = new quad_list();
      if (savedL->truelist) merged_true->insert(merged_true->end(), savedL->truelist->begin(), savedL->truelist->end());
      if (R->truelist)      merged_true->insert(merged_true->end(), R->truelist->begin(), R->truelist->end());
      $$->truelist = merged_true;

      if (R->falselist) $$->falselist = new quad_list(*(R->falselist));
      else $$->falselist = new quad_list(); // Or nullptr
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
      // 1) Sanity‐check
      if (!checkAssignable(symbolTable, $1->sym, yylineno)) YYERROR;

      // 2) Evaluate and flatten the Right-Hand Side (RHS)
      expr* rhs_evaluated = $3; // $3 is the original RHS expression
      if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
          rhs_evaluated = emit_bool(rhs_evaluated); // Now rhs_evaluated is a simple value (const or temp var)
      }
      // Ensure rhs_evaluated is not null if $3 was, for safety in emit
      if (!rhs_evaluated) {
          // Handle error or assign a default like nil_e if appropriate for your language
          // For now, let's assume $3 always yields a valid expr* or YYERROR occurs earlier
          // If $3 can be an empty production that results in $$=nullptr, this needs handling.
          // For now, we'll proceed assuming rhs_evaluated is valid after this.
      }


      if ($1 && $1->type == tableitem_e) { // Check $1 for null
        // Table item assignment: table[index] = rhs_evaluated
        if ($1->index && rhs_evaluated) { // Check components for null
            emit(tablesetelem,
                 $1->index,       // ARG1 = index expr
                 rhs_evaluated,   // ARG2 = value expr to assign
                 $1);             // RESULT = table lvalue expr (its sym is the table symbol)
        }
        // The value of a table assignment expression is the value assigned.
        // For chaining: $$ should represent rhs_evaluated.
        // Create a new temporary to hold this value for chaining, to avoid issues if rhs_evaluated is a const.
        expr* chain_temp_for_table_assign = newtemp();
        if (rhs_evaluated && chain_temp_for_table_assign) {
            emit(assign, rhs_evaluated, nullptr, chain_temp_for_table_assign);
        }
        $$ = chain_temp_for_table_assign;

      } else if ($1) { // Simple variable assignment: lvalue = rhs_evaluated
                       // (and $1 is not null)

        // QUAD 1: The actual assignment (e.g., four = 4)
        // Result is $1 (the lvalue symbol), Arg1 is rhs_evaluated
        if (rhs_evaluated) { // Ensure rhs_evaluated is not null
            emit(assign, rhs_evaluated, nullptr, $1);
        }

        // QUAD 2: For chaining, the result of this assignment expression
        // is the value that was assigned. Store this in a new temporary.
        // The PDF example "assign ^0 four" means: temp_for_chaining = value_of_four_after_assign
        expr* chain_temp = newtemp();
        if (chain_temp) { // Ensure newtemp() didn't fail
            // Source is $1 (the lvalue, which now holds the new value)
            // Destination is chain_temp
            emit(assign, $1, nullptr, chain_temp);
        }
        $$ = chain_temp; // This temp becomes the value of the assignexpr for further chaining

      } else { // $1 (lvalue) was null
          yyerror("Lvalue of assignment is invalid/null");
          $$ = nullptr; // Or some error expr
      }
  }
;




primary
  : lvalue                { $$ = $1; }
  | normal_call           { $$ = $1; }
  | method_call           { $$ = $1; }
  | objectdef             { $$ = $1; }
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
        sprintf(tmpname_buffer, "$anon%d", anonCount++);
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