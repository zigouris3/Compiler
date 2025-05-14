#include "quads.h"
#include <string.h>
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


// Create a fresh expression node
expr* newexpr(expr_t type) {
    expr* e = new expr();
    e->type     = type;
    e->sym      = nullptr;
    e->index    = nullptr;
    e->numConst = 0.0;
    e->boolConst= false;
    e->strConst.clear();
    // Initialize the backpatching lists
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
    if (!list1) return list2;
    if (!list2) return list1;
    
    quad_list* result = new quad_list(*list1);
    result->insert(result->end(), list2->begin(), list2->end());
    return result;
}

void backpatch(quad_list* list, unsigned label) {
    if (!list) return;
    
    std::cout << "Backpatching quads (to label " << label << "): ";
    for (unsigned quad_idx : *list) {
        std::cout << quad_idx << " ";
        if (quad_idx >= quads.size()) {
            std::cerr << "Error: Trying to backpatch quad " << quad_idx 
                      << " but there are only " << quads.size() << " quads" << std::endl;
            continue;
        }
        
        // Create new result if it doesn't exist
        if (!quads[quad_idx].result) {
            quads[quad_idx].result = newexpr_constnum(label);
            std::cout << "(created new result=" << label << ") ";
        } else {
            // Update existing result
            quads[quad_idx].result->numConst = label;
            quads[quad_idx].result->type = constnum_e;
            std::cout << "(updated result=" << label << ") ";
        }
    }
    std::cout << std::endl;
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
    // If it's already a backpatchable boolean expression, return it
    if (e->type == boolexpr_e) return e;

    // Otherwise, create a new boolean expression
    expr* b = newexpr(boolexpr_e);

    // "if e == true goto ___"
    b->truelist = newlist(nextquad());
    emit(if_eq, e, newexpr_constbool(true), nullptr);

    // "else jump ___"
    b->falselist = newlist(nextquad());
    emit(jump, nullptr, nullptr, nullptr);

    return b;
}

// String constant
expr* newexpr_conststring(const std::string& s) {
    expr* e = newexpr(conststring_e);
    e->strConst = s;
    return e;
}

// Temporary variable
expr* newtemp() {
    std::ostringstream oss;
    oss << "_t" << tempCounter++;
    std::string name = oss.str();

    if (!symbolTable.insertLocalVar(name)) {
        std::cerr << "Failed to insert temporary variable: " << name << std::endl;
        std::exit(1);
    }
    Symbol* sym = symbolTable.lookup(name, false, true);
    expr* e = newexpr(var_e);
    e->sym = sym;
    return e;
}

// Reset the temporary variable counter
void resettemp() {
    tempCounter = 0;
}


// Patch the label of a specific quad
void patchlabel(unsigned quad, unsigned label) {
    if (quad >= quads.size()) {
        std::cerr << "Error: Trying to patch quad " << quad 
                  << " but there are only " << quads.size() << " quads" << std::endl;
        return;
    }
    quads[quad].label = label;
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
    // 1) make a temp to hold the boolean
    expr* temp = newtemp();

    // 2) patch every “true” branch to right _before_ the true‐assign
    backpatch(e->truelist, nextquad());

    // 3) emit the “true” assignment
    emit(assign, newexpr_constbool(true), nullptr, temp);

    // 4) emit a jump that will skip over the false‐assign, remember its index
    unsigned skipFalse = nextquad();
    emit(jump, nullptr, nullptr, nullptr);

    // 5) patch every “false” branch to land _right here_
    backpatch(e->falselist, nextquad());

    // 6) emit the “false” assignment
    emit(assign, newexpr_constbool(false), nullptr, temp);

    // 7) now fix that skip‐jump so it jumps to _after_ the false‐assign
    quad_list* l = newlist(skipFalse);
    backpatch(l, nextquad());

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
    out << std::left << std::setw(5) << "NO." << std::setw(16) << "OPCODE" << std::setw(12)
        << "RESULT" << std::setw(12) << "ARG1" << std::setw(12) << "ARG2" << "LABEL" << std::endl;

    for (unsigned i = 0; i < currQuad; ++i) {
        auto &q = quads[i];
        out << "#" << std::left << std::setw(4) << i + 1
            << std::setw(16) << iopcodeToString[q.op];

        std::ostringstream result, arg1, arg2;
        printOperand(q.result, result);
        printOperand(q.arg1, arg1);
        printOperand(q.arg2, arg2);

        out << std::setw(12) << result.str()
            << std::setw(12) << arg1.str()
            << std::setw(12) << arg2.str()
            << "[line " << q.line << "]" << std::endl;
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