#ifndef AVM_H
#define AVM_H

#include <string>
#include <vector>
#include <unordered_map>
#include <stack>
#include <iostream>
#include <fstream>
#include <cstring>
#include <functional>
#include <cassert>
#include <cmath>


#define AVM_ENV_SAVEDTOPSP_OFFSET   1   
#define AVM_ENV_SAVEDTOP_OFFSET     2   
#define AVM_ENV_SAVEDPC_OFFSET      3   
#define AVM_ENV_NUMACTUALS_OFFSET   4  




// VM opcodes (must match target_code.h)
enum avm_opcode {
    assign_v = 0, add_v, sub_v,
    mul_v, div_v, mod_v,
    uminus_v, and_v, or_v,
    not_v, jeq_v, jne_v,
    jle_v, jge_v, jlt_v,
    jgt_v, jump_v, call_v,
    pusharg_v, funcenter_v, funcexit_v,
    newtable_v, tablegetelem_v, tablesetelem_v,
    nop_v
};

// VM argument types (must match target_code.h)
enum avm_memcell_t {
    number_m = 0,
    string_m = 1,
    bool_m = 2,
    table_m = 3,
    userfunc_m = 4,
    libfunc_m = 5,
    nil_m = 6,
    undef_m = 7
};

// Forward declarations
struct avm_table;
struct avm_memcell;

// Table reference counting
struct avm_table_bucket {
    avm_memcell* key;
    avm_memcell* value;
    avm_table_bucket* next;
};

struct avm_table {
    unsigned refCounter;
    avm_table_bucket* strIndexed[211];  // Hash table for string keys
    avm_table_bucket* numIndexed[211];  // Hash table for numeric keys
    unsigned total;
    
    avm_table();
    ~avm_table();
    void incRefCounter() { ++refCounter; }
    void decRefCounter();
};

// Memory cell
struct avm_memcell {
    avm_memcell_t type;
    union {
        double numVal;
        char* strVal;
        bool boolVal;
        avm_table* tableVal;
        unsigned funcVal;
        char* libfuncVal;
    } data;
};

// VM instruction argument
struct vmarg {
    unsigned char type;
    unsigned val;
};

// VM instruction
struct instruction {
    unsigned char opcode;
    vmarg result;
    vmarg arg1;
    vmarg arg2;
    unsigned srcLine;
};

// User function info
struct userfunc {
    unsigned address;
    unsigned localSize;
    std::string id;
};

// VM registers and memory
constexpr unsigned AVM_STACKSIZE = 4096;
constexpr unsigned AVM_WIPEOUT = 0xDEADBEEF;  // Special value to mark unused cells
constexpr unsigned AVM_STACKENV_SIZE = 4;  // Size of activation record

// VM state
class AlphaVM {
private:
    // Program data loaded from binary
    std::vector<double> numConsts;
    std::vector<std::string> stringConsts;
    std::vector<std::string> namedLibfuncs;
    std::vector<userfunc> userFuncs;
    std::vector<instruction> code;
    unsigned totalGlobals;
    
    // Runtime state
    avm_memcell stack[AVM_STACKSIZE];
    avm_memcell retval;
    unsigned top;  // Top of stack
    unsigned topsp; // Top stack pointer (for activation records)
    unsigned pc;   // Program counter
    unsigned currLine;
    bool executionFinished;
    unsigned totalActuals;  // Total actual arguments
    
    // Library function map
    typedef void (AlphaVM::*library_func_t)();
    std::unordered_map<std::string, library_func_t> libFuncs;
    
    // Helper functions
    avm_memcell* translate_operand(vmarg* arg, avm_memcell* reg);
    void avm_assign(avm_memcell* lv, avm_memcell* rv);
    void execute_cycle();
    
    // Type conversion functions
    std::string avm_tostring(avm_memcell* m);
    bool avm_tobool(avm_memcell* m);
    double avm_tonumber(avm_memcell* m);
    
    // Memory management
    void avm_memcellclear(avm_memcell* m);
    void avm_dec_top();
    void avm_push_envvalue(unsigned val);
    unsigned avm_get_envvalue(unsigned i);
    void avm_callsaveenvironment();
    unsigned avm_totalactuals();
    // Execution functions for each opcode
    void execute_assign();
    void execute_add();
    void execute_sub();
    void execute_mul();
    void execute_div();
    void execute_mod();
    void execute_uminus();
    void execute_and();
    void execute_or();
    void execute_not();
    void execute_jeq();
    void execute_jne();
    void execute_jle();
    void execute_jge();
    void execute_jlt();
    void execute_jgt();
    void execute_jump();
    void execute_call();
    void execute_pusharg();
    void execute_funcenter();
    void execute_funcexit();
    void execute_newtable();
    void execute_tablegetelem();
    void execute_tablesetelem();
    void execute_nop();
    /* vm/avm.cpp  ------------------------------------ */
    void avm_restore_environment();


    
    // Arithmetic operation helpers
    typedef double (*arithmetic_func_t)(double, double);
    void execute_arithmetic(arithmetic_func_t op);
    
    // Table operations
    avm_memcell* avm_tablegetelem(avm_table* table, avm_memcell* key);
    void avm_tablesetelem(avm_table* table, avm_memcell* key, avm_memcell* value);
    
    // Library functions
    void libfunc_print();
    void libfunc_typeof();
    void libfunc_totalarguments();
    void libfunc_argument();
    void libfunc_input();
    void libfunc_objectmemberkeys();
    void libfunc_objecttotalmembers();
    void libfunc_objectcopy();
    void libfunc_strtonum();
    void libfunc_sqrt();
    void libfunc_cos();
    void libfunc_sin();
    
    // Error handling
    void avm_error(const std::string& msg);
    void avm_warning(const std::string& msg);
    
    // Initialization
    void initializeLibraryFunctions();
    void initializeStack();
    
public:
    AlphaVM();
    ~AlphaVM();
    
    // Load and execute
    bool loadBinary(const std::string& filename);
    void run();
    
    // Debugging
    void printStack(int count = 10);
    void printInstruction(unsigned index);
};

#endif // AVM_H