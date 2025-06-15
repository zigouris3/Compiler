#ifndef TARGET_CODE_H
#define TARGET_CODE_H

#include <vector>
#include <unordered_map>
#include <string>
#include <fstream>
#include "quads.h"
#include "symTable.h"


enum {
    AVM_ENV_NUMACTUALS_OFFSET = 0,
    AVM_ENV_SAVEDPC_OFFSET    = 1,
    AVM_ENV_SAVEDTOP_OFFSET   = 2,
    AVM_ENV_SAVEDTOPSP_OFFSET = 3
};
// VM instruction opcodes
enum vmopcode {
    assign_v, add_v, sub_v,
    mul_v, div_v, mod_v,
    uminus_v, and_v, or_v,
    not_v, jeq_v, jne_v,
    jle_v, jge_v, jlt_v,
    jgt_v, jump_v, call_v,
    pusharg_v, funcenter_v, funcexit_v,
    newtable_v, tablegetelem_v, tablesetelem_v,
    nop_v
};

// VM argument types
enum vmarg_t {
    label_a = 0,
    global_a = 1,
    formal_a = 2,
    local_a = 3,
    number_a = 4,
    string_a = 5,
    bool_a = 6,
    nil_a = 7,
    userfunc_a = 8,
    libfunc_a = 9,
    retval_a = 10
};

// VM argument structure
struct vmarg {
    vmarg_t type;
    unsigned val;
};

// VM instruction structure
struct instruction {
    vmopcode opcode;
    vmarg result;
    vmarg arg1;
    vmarg arg2;
    unsigned srcLine;
};

// Incomplete jump structure
struct incomplete_jump {
    unsigned instrNo;     // Instruction number of jump
    unsigned iaddress;    // Target quad address
};

// User function info
struct userfunc {
    unsigned address;
    unsigned localSize;
    std::string id;
};

// Constant tables
extern std::vector<double> numConsts;
extern std::vector<std::string> stringConsts;
extern std::vector<std::string> namedLibfuncs;
extern std::vector<userfunc> userFuncs;

// Maps for constant lookup
extern std::unordered_map<double, unsigned> numConstsMap;
extern std::unordered_map<std::string, unsigned> stringConstsMap;
extern std::unordered_map<std::string, unsigned> namedLibfuncsMap;
extern std::unordered_map<std::string, unsigned> userFuncsMap;

// Instructions and related data
extern std::vector<instruction> instructions;
extern unsigned totalInstr;
extern unsigned currInstr;

// Incomplete jumps list
extern std::vector<incomplete_jump> incompleteJumps;

// Function stack for nested functions
extern std::vector<std::vector<unsigned>> funcstack;

// Main functions
void generate();
void generate_all();

// Operand creation
void make_operand(expr* e, vmarg* arg);
void make_numberoperand(vmarg* arg, double val);
void make_booloperand(vmarg* arg, bool val);
void make_retvaloperand(vmarg* arg);
 void avm_restore_environment();
// Constant handling
unsigned consts_newnumber(double n);
unsigned consts_newstring(const std::string& s);
unsigned libfuncs_newused(const std::string& s);
unsigned userfuncs_newfunc(Symbol* sym);

// Instruction emission
void emit_instruction(instruction* instr);
void emit(vmopcode op, vmarg* arg1, vmarg* arg2, vmarg* result, unsigned line = 0);
bool vmargs_equal(const vmarg& a, const vmarg& b);
bool is_simple_assign(const instruction& instr);
bool uses_vmarg(const instruction& instr, const vmarg& arg);
bool modifies_vmarg(const instruction& instr, const vmarg& arg);
void peephole_optimize();

// Add extern declaration for instruction-to-quad mapping
extern std::vector<int> instrToQuad;
// Jump handling
void add_incomplete_jump(unsigned instrNo, unsigned iaddress);
void patch_incomplete_jumps();

// Binary file generation
void generate_binary_file(const std::string& filename);

// Generate functions for each opcode
void generate_ADD(quad* q);
void generate_SUB(quad* q);
void generate_MUL(quad* q);
void generate_DIV(quad* q);
void generate_MOD(quad* q);
void generate_UMINUS(quad* q);
void generate_NEWTABLE(quad* q);
void generate_TABLEGETELEM(quad* q);
void generate_TABLESETELEM(quad* q);
void generate_ASSIGN(quad* q);
void generate_NOP(quad* q);
void generate_JUMP(quad* q);
void generate_IF_EQ(quad* q);
void generate_IF_NOTEQ(quad* q);
void generate_IF_GREATER(quad* q);
void generate_IF_GREATEREQ(quad* q);
void generate_IF_LESS(quad* q);
void generate_IF_LESSEQ(quad* q);
void generate_NOT(quad* q);
void generate_OR(quad* q);
void generate_AND(quad* q);
void generate_PARAM(quad* q);
void generate_CALL(quad* q);
void generate_GETRETVAL(quad* q);
void generate_FUNCSTART(quad* q);
void generate_RETURN(quad* q);
void generate_FUNCEND(quad* q);

// Helper functions
void expand_instructions();
unsigned nextinstructionlabel();
void reset_operand(vmarg* arg);
void print_instructions();

#endif // TARGET_CODE_H