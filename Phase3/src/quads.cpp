#include "quads.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>    // for boolalpha
#include <cmath>      // for floor()

std::vector<quad> quads;
unsigned currQuad = 0;
unsigned tempCounter = 0;
extern int yylineno;  
extern SymbolTable symbolTable;

// Definitions for opcode→string mapping (must match enum order)
const char* iopcodeToString[] = {
    "assign", "add",    "sub",   "mul",      "div",       "mod",
    "uminus", "and",    "or",    "not",      "if_eq",     "if_noteq",
    "if_less","if_lesseq","if_greater","if_greatereq",
    "jump",   "call",   "param", "return",   "getretval",
    "funcstart","funcend","tablecreate","tablegetelem","tablesetelem"
};

void check_arith(expr* e, const char* op) {
    if (!e) {
        std::cerr << "Error at line " << yylineno
                  << ": null operand for '" << op << "'\n";
        
    }
    switch (e->type) {
      case constnum_e:
      case arithexpr_e:
      case var_e:
      case tableitem_e:
        // all OK
        break;
      default:
        std::cerr << "Error at line " << yylineno
                  << ": operator '" << op
                  << "' applied to non-numeric operand\n";
        
    }
}

expr* ensureTemp(expr* e) {
  if (isTemp(e)) return e;
  expr* tmp = newtemp();
  emit(assign, e, nullptr, tmp);
  return tmp;
}
// Create a fresh expression node
expr* newexpr(expr_t type) {
    expr* e = new expr();
    e->type     = type;
    e->sym      = nullptr;
    e->index    = nullptr;
    e->numConst = 0.0;
    e->boolConst= false;
    e->strConst.clear();

    e->truelist = nullptr;
    e->falselist = nullptr;
    e->nextlist = nullptr;
    e->breaklist = nullptr;
    e->continuelist = nullptr;
    
    return e;
}

unsigned nextquad() {
    return currQuad;
}

quad_list* newlist(unsigned quad) {
    quad_list* list = new quad_list();
    list->push_back(quad);
    return list;
}

quad_list* merge(quad_list* list1, quad_list* list2) {
    // Added prints from your output
    std::cout << "merge: list1 (size " << list1->size() << "): "; for(int q: *list1) std::cout << q << " "; std::cout << std::endl;
    std::cout << "merge: list2 (size " << list2->size() << "): "; for(int q: *list2) std::cout << q << " "; std::cout << std::endl;

    if (!list1) { // If list1 is null
        // My previous suggestion: return list2 ? new quad_list(*list2) : new quad_list();
        // Let's simplify for now:
        if (!list2) return new quad_list(); // Both null, return new empty
        return new quad_list(*list2);       // list1 null, list2 not null, return copy of list2
    }
    if (!list2) { // list1 not null, list2 is null
        return new quad_list(*list1);       // return copy of list1
    }

    // Both list1 and list2 are non-null
    quad_list* result = new quad_list(*list1); // result gets a COPY of list1's elements
    result->insert(result->end(), list2->begin(), list2->end()); // Appends elements of list2 to result

    // std::cout << "merge: result (size " << result->size() << "): "; for(int q: *result) std::cout << q << " "; std::cout << std::endl;
    return result;
}

void backpatch(quad_list* list, unsigned label) {
    if (!list || list->empty()) return;
    
    for (unsigned quad_idx : *list) {
        patchlabel(quad_idx, label);
    }
}

void patchlabel(unsigned quad_idx, unsigned label) {
    if (quad_idx >= quads.size()) { // For quad 1, quads.size() should be >=2
        std::cerr << "WARN: patchlabel: quad_idx " << quad_idx << " out of bounds (size " << quads.size() << ")" << std::endl;
        return;
    }
    // When quad_idx is 1, label is 7
    if (!quads[quad_idx].result) { // quads[1].result was initially nullptr for the jump
        quads[quad_idx].result = newexpr_constnum(static_cast<double>(label));
    } else {
        quads[quad_idx].result->numConst = static_cast<double>(label);
        quads[quad_idx].result->type = constnum_e;
    }
}

expr* lvalue_expr(Symbol* sym) {
    expr* e = new expr();
    memset(e, 0, sizeof(expr));
    e->sym = sym;
    switch (sym->type) {
    case SymbolType::GLOBAL_VAR:
    case SymbolType::LOCAL_VAR:
    case SymbolType::FORMAL_ARG:
        e->type = var_e;
        break;
    case SymbolType::USER_FUNC:
        e->type = programfunc_e;
        break;
    case SymbolType::LIB_FUNC:
        e->type = libraryfunc_e;
        break;
    default:
        std::cerr << "Error: Invalid symbol type for lvalue_expr" << std::endl;
        delete e;
        return nullptr;
    }
    return e;
}
// Numeric constant
expr* newexpr_constnum(double n) {
    expr* e = newexpr(constnum_e);
    e->numConst = n;
    return e;
}

// Boolean constant
expr* newexpr_constbool(bool b) {
    expr* e = newexpr(constbool_e);
    e->boolConst = b;
    return e;
}

expr* make_bool(expr* e) {
  expr* r = newexpr(boolexpr_e);
  r->truelist  = new quad_list();
  r->falselist = new quad_list();

  unsigned t = nextquad();
  emit(if_eq, e, newexpr_constbool(true), nullptr);
  r->truelist->push_back(t);

  unsigned f = nextquad();
  emit(jump, nullptr, nullptr, nullptr);
  r->falselist->push_back(f);

  return r;
}



expr* emit_relop(expr* left, expr* right, iopcode op) {
    expr* result = newexpr(boolexpr_e);
    
    // Initialize lists
    result->truelist = new quad_list();
    result->falselist = new quad_list();
    
    // Emit the comparison operation
    unsigned trueJump = nextquad();
    emit(op, left, right, nullptr);
    result->truelist->push_back(trueJump);
    
    // Emit the jump for the false case
    unsigned falseJump = nextquad();
    emit(jump, nullptr, nullptr, nullptr);
    result->falselist->push_back(falseJump);
    
    return result;
}

// String constant
expr* newexpr_conststring(const std::string& s) {
    expr* e = newexpr(conststring_e);
    e->strConst = s;
    return e;
}

// Temporary variable
// In quads.cpp
expr* newtemp() {
    std::ostringstream oss;
    oss << "_t" << tempCounter++;
    std::string name_str = oss.str();

    if (!symbolTable.insertLocalVar(name_str)) {
        std::cerr << "FATAL: Failed to insert temporary variable: " << name_str << " at line " << yylineno << std::endl;
        std::exit(1);
    }
    Symbol* sym_from_lookup = symbolTable.lookup(name_str, false, true);

    if (!sym_from_lookup) {
        std::cerr << "FATAL: Lookup for just-inserted temp '" << name_str << "' failed at line " << yylineno << "! Scope: " << symbolTable.getCurrentScopeLevel() << std::endl;
        // Optionally print current scope contents here for more debug info
        symbolTable.print(); // Temporary: print whole table to see
        std::exit(1);
    }
    if (sym_from_lookup->name != name_str) {
        std::cerr << "FATAL: Lookup for temp '" << name_str << "' returned symbol with different name: '" << sym_from_lookup->name << "'" << std::endl;
        std::exit(1);
    }

    // std::cerr << "DEBUG: newtemp created sym: " << sym_from_lookup->name << " at scope " << sym_from_lookup->scopeLevel << std::endl;

    expr* e = newexpr(var_e);
    e->sym = sym_from_lookup;
    return e;
}

// Reset the temporary variable counter
void resettemp() {
    tempCounter = 0;
}




// Make sure jump instructions use result for the target
void emit(iopcode op, expr* arg1, expr* arg2, expr* result) {
    quad q;
    q.op     = op;
    q.arg1   = arg1;
    q.arg2   = arg2;
    q.result = result;
    q.label  = currQuad;
    q.line   = yylineno;  // Make sure this is available
    
    quads.push_back(q);
    currQuad++;
}

// If e is a tableitem, generate a TABLEGETELEM quad
expr* emit_iftableitem(expr* e) {
    if (!e || e->type != tableitem_e) return e;
    expr* temp = newtemp();
    emit(tablegetelem, e, e->index, temp);
    return temp;
}

expr* emit_bool(expr* e) {
    // Skip if not a boolean expression with lists
    if (e->type != boolexpr_e || (!e->truelist && !e->falselist)) {
        return e;
    }
    
    // Create a temp to hold the boolean value
    expr* temp = newtemp();
    
    // Backpatch the true list to here
    backpatch(e->truelist, nextquad());
    
    // Emit true assignment
    emit(assign, newexpr_constbool(true), nullptr, temp);
    
    // Jump to the end to avoid the false assignment
    unsigned skipFalse = nextquad();
    emit(jump, nullptr, nullptr, nullptr);
    
    // Backpatch the false list to here
    backpatch(e->falselist, nextquad());
    
    // Emit false assignment
    emit(assign, newexpr_constbool(false), nullptr, temp);
    
    // Patch the jump to skip false
    backpatch(newlist(skipFalse), nextquad());
    
    return temp;
}


// Print a list (for debugging)
void printList(quad_list* list) {
    if (!list) {
        std::cout << "null list" << std::endl;
        return;
    }
    
    std::cout << "List: ";
    for (unsigned quad_idx : *list) {
        std::cout << quad_idx << " ";
    }
    std::cout << std::endl;
}

static void printOperand(expr* e, std::ostream& out) {
    if (!e) {
        out << "_";
        return;
    }
    
    switch (e->type) {
      case constnum_e:
        // For numeric constants, check if they're jump targets
        // and print them as-is
        if (floor(e->numConst) == e->numConst)
            out << static_cast<long>(e->numConst);
        else
            out << e->numConst;
        break;
        
      case constbool_e:
        out << (e->boolConst ? "true" : "false");
        break;
        
      case conststring_e:
        out << "\"" << e->strConst << "\"";
        break;
        
      case nil_e:
        out << "nil";
        break;
        
      default:
        if (e->sym)
            out << e->sym->name;
        else
            out << "_";
    }
}

void printJumpQuads() {
    std::cout << "DEBUG: Dump of all jump quads after backpatching:" << std::endl;
    for (unsigned i = 0; i < quads.size(); ++i) {
        auto& q = quads[i];
        if (q.op == jump || q.op == if_eq || q.op == if_noteq || q.op == if_greater || 
            q.op == if_greatereq || q.op == if_less || q.op == if_lesseq) {
            
            std::cout << "#" << i+1 << " " << iopcodeToString[q.op] << " ";
            
            if (q.result) {
                std::cout << "result type=" << q.result->type;
                if (q.result->type == constnum_e) {
                    std::cout << " value=" << q.result->numConst;
                }
            } else {
                std::cout << "result=null";
            }
            
            std::cout << std::endl;
        }
    }
}
void printQuads() {
    std::ofstream out("quads.txt");
    out << std::left
        << std::setw(5)  << "NO."
        << std::setw(16) << "OPCODE"
        << std::setw(12) << "RESULT"
        << std::setw(12) << "ARG1"
        << std::setw(12) << "ARG2"
        << "LABEL" << std::endl;

    for (unsigned i = 0; i < currQuad; ++i) {
        auto& q = quads[i];

        // Print the quad number as “#1, #2, …”
        out << "#" << std::left << std::setw(4) << (i + 1)
            << std::setw(16) << iopcodeToString[q.op];

        // Build each column
        std::ostringstream result, arg1, arg2;

        // —— RESULT column: bump jump‐targets to 1-based
        if (q.op == jump
         || q.op == if_eq   || q.op == if_noteq
         || q.op == if_less || q.op == if_lesseq
         || q.op == if_greater || q.op == if_greatereq) {
            if (q.result) {
                long tgt = static_cast<long>(q.result->numConst) + 1;
                result << tgt;
            } else {
                result << "_";
            }
        } else {
            printOperand(q.result, result);
        }

        // ARG1 and ARG2 are unchanged
        printOperand(q.arg1, arg1);
        printOperand(q.arg2, arg2);

        // Finally emit the row
        out << std::setw(12) << result.str()
            << std::setw(12) << arg1.str()
            << std::setw(12) << arg2.str()
            << "[line " << q.line << "]"
            << std::endl;
    }
}

void testBackpatching() {
    std::cout << "\n=== Comprehensive Backpatching Test ===" << std::endl;
    
    // Test 1: Simple conditional jump
    std::cout << "\nTest 1: Simple conditional with truelist/falselist" << std::endl;
    currQuad = 0;
    quads.clear();
    
    // Create: if x > 5 then ... else ...
    emit(if_greater, newexpr_constnum(5), newexpr_constnum(3), nullptr);  // Quad 0
    emit(jump, nullptr, nullptr, nullptr);                               // Quad 1
    
    quad_list* truelist = newlist(0);   // if_greater jumps here when true
    quad_list* falselist = newlist(1);  // jump goes here when false
    
    backpatch(truelist, 10);    // True case jumps to 10
    backpatch(falselist, 20);   // False case jumps to 20
    
    printJumpQuads();
    
    // Verify results
    assert(quads[0].result != nullptr && quads[0].result->numConst == 10);
    assert(quads[1].result != nullptr && quads[1].result->numConst == 20);
    std::cout << "✓ Test 1 passed" << std::endl;
    
    delete truelist;
    delete falselist;
    
    // Test 2: Merging lists (simulating AND operation)
    std::cout << "\nTest 2: Merging lists (AND operation)" << std::endl;
    currQuad = 0;
    quads.clear();
    
    // Create: (x > 5) AND (y < 10)
    emit(if_greater, newexpr_constnum(5), newexpr_constnum(3), nullptr);  // Quad 0
    emit(jump, nullptr, nullptr, nullptr);                               // Quad 1
    emit(if_less, newexpr_constnum(7), newexpr_constnum(10), nullptr);    // Quad 2
    emit(jump, nullptr, nullptr, nullptr);                               // Quad 3
    
    quad_list* left_true = newlist(0);
    quad_list* left_false = newlist(1);
    quad_list* right_true = newlist(2);
    quad_list* right_false = newlist(3);
    
    // Simulate AND logic
    backpatch(left_true, 2);  // If first is true, check second
    quad_list* and_true = right_true;  // AND is true only if both are true
    quad_list* and_false = merge(left_false, right_false);  // AND is false if either is false
    
    backpatch(and_true, 30);   // Both true, jump to 30
    backpatch(and_false, 40);  // At least one false, jump to 40
    
    printJumpQuads();
    
    // Verify results
    assert(quads[0].result != nullptr && quads[0].result->numConst == 2);  // Jump to check second condition
    assert(quads[2].result != nullptr && quads[2].result->numConst == 30); // Both true case
    assert(quads[1].result != nullptr && quads[1].result->numConst == 40); // First false case
    assert(quads[3].result != nullptr && quads[3].result->numConst == 40); // Second false case
    std::cout << "✓ Test 2 passed" << std::endl;
    
    delete and_false;  // and_true is just a pointer to right_true, don't delete twice
    
    // Test 3: Complex expression simulation
    std::cout << "\nTest 3: Complex boolean expression" << std::endl;
    currQuad = 0;
    quads.clear();
    
    // Simulate: x = (a > b) OR (c < d)
    emit(if_greater, newexpr_constnum(1), newexpr_constnum(2), nullptr);  // Quad 0
    emit(jump, nullptr, nullptr, nullptr);                               // Quad 1
    emit(if_less, newexpr_constnum(3), newexpr_constnum(4), nullptr);     // Quad 2
    emit(jump, nullptr, nullptr, nullptr);                               // Quad 3
    
    // Simulate OR logic
    quad_list* first_true = newlist(0);
    quad_list* first_false = newlist(1);
    quad_list* second_true = newlist(2);
    quad_list* second_false = newlist(3);
    
    backpatch(first_false, 2);  // If first is false, check second
    quad_list* or_true = merge(first_true, second_true);  // OR is true if either is true
    quad_list* or_false = second_false;  // OR is false only if both are false
    
    // Final assignment
    emit(assign, newexpr_constbool(true), nullptr, newexpr_constnum(50));  // Quad 4: true value
    emit(jump, nullptr, nullptr, nullptr);                                // Quad 5: skip false
    emit(assign, newexpr_constbool(false), nullptr, newexpr_constnum(50)); // Quad 6: false value
    
    backpatch(or_true, 4);    // True case: jump to true assignment
    backpatch(or_false, 6);   // False case: jump to false assignment
    
    quad_list* skip_false = newlist(5);
    backpatch(skip_false, 7); // Skip past false assignment
    
    printJumpQuads();
    
    // Verify results
    assert(quads[1].result != nullptr && quads[1].result->numConst == 2);  // First false, check second
    assert(quads[0].result != nullptr && quads[0].result->numConst == 4);  // First true, assign true
    assert(quads[2].result != nullptr && quads[2].result->numConst == 4);  // Second true, assign true
    assert(quads[3].result != nullptr && quads[3].result->numConst == 6);  // Both false, assign false
    assert(quads[5].result != nullptr && quads[5].result->numConst == 7);  // Skip past false assignment
    std::cout << "✓ Test 3 passed" << std::endl;
    
    delete or_true;
    delete skip_false;
    
    std::cout << "\n=== All Tests Passed! ===" << std::endl;
}


// Add this to your quads.cpp file
void free_expr(expr* e) {
    if (!e) return;
    
    // Free the lists
    delete e->truelist;
    delete e->falselist;
    delete e->nextlist;
    delete e->breaklist;
    delete e->continuelist;
    
    // Don't delete e->sym or e->index as they might be shared
    
    delete e;
}

// Call this when done with an expression