#include "avm.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>


// Hash function for table indexing
static unsigned hashString(const char* str) {
    unsigned hash = 0;
    while (*str) {
        hash = hash * 33 + *str++;
    }
    return hash % 211;
}

static unsigned hashNumber(double num) {
    return static_cast<unsigned>(std::abs(num)) % 211;
}

// Table implementation
avm_table::avm_table() : refCounter(0), total(0) {
    for (int i = 0; i < 211; i++) {
        strIndexed[i] = nullptr;
        numIndexed[i] = nullptr;
    }
}

avm_table::~avm_table() {
    // Clean up all buckets
    for (int i = 0; i < 211; i++) {
        avm_table_bucket* curr = strIndexed[i];
        while (curr) {
            avm_table_bucket* next = curr->next;
            delete curr->key;
            delete curr->value;
            delete curr;
            curr = next;
        }
        
        curr = numIndexed[i];
        while (curr) {
            avm_table_bucket* next = curr->next;
            delete curr->key;
            delete curr->value;
            delete curr;
            curr = next;
        }
    }
}

void avm_table::decRefCounter() {
    assert(refCounter > 0);
    if (--refCounter == 0) {
        delete this;
    }
}

// AlphaVM Constructor
AlphaVM::AlphaVM() : top(AVM_STACKSIZE - 1), topsp(AVM_STACKSIZE - 1), 
                     pc(0), currLine(0), executionFinished(false), totalActuals(0) {
    initializeStack();
    initializeLibraryFunctions();
}

AlphaVM::~AlphaVM() {
    // Clean up any remaining tables in stack
    for (unsigned i = 0; i < AVM_STACKSIZE; i++) {
        avm_memcellclear(&stack[i]);
    }
    avm_memcellclear(&retval);
}

void AlphaVM::initializeStack() {
    for (unsigned i = 0; i < AVM_STACKSIZE; i++) {
        stack[i].type = undef_m;
    }
    retval.type = undef_m;
}

void AlphaVM::initializeLibraryFunctions() {
    libFuncs["print"] = &AlphaVM::libfunc_print;
    libFuncs["typeof"] = &AlphaVM::libfunc_typeof;
    libFuncs["totalarguments"] = &AlphaVM::libfunc_totalarguments;
    libFuncs["argument"] = &AlphaVM::libfunc_argument;
    libFuncs["input"] = &AlphaVM::libfunc_input;
    libFuncs["objectmemberkeys"] = &AlphaVM::libfunc_objectmemberkeys;
    libFuncs["objecttotalmembers"] = &AlphaVM::libfunc_objecttotalmembers;
    libFuncs["objectcopy"] = &AlphaVM::libfunc_objectcopy;
    libFuncs["strtonum"] = &AlphaVM::libfunc_strtonum;
    libFuncs["sqrt"] = &AlphaVM::libfunc_sqrt;
    libFuncs["cos"] = &AlphaVM::libfunc_cos;
    libFuncs["sin"] = &AlphaVM::libfunc_sin;
}

bool AlphaVM::loadBinary(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }
    
    // Read magic number
    unsigned magic;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    if (magic != 340200501) {
        std::cerr << "Error: Invalid magic number" << std::endl;
        return false;
    }
    
    // Read string constants
    unsigned strCount;
    file.read(reinterpret_cast<char*>(&strCount), sizeof(strCount));
    stringConsts.resize(strCount);
    for (unsigned i = 0; i < strCount; i++) {
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        stringConsts[i] = std::string(buffer);
        delete[] buffer;
    }
    
    // Read number constants
    unsigned numCount;
    file.read(reinterpret_cast<char*>(&numCount), sizeof(numCount));
    numConsts.resize(numCount);
    for (unsigned i = 0; i < numCount; i++) {
        file.read(reinterpret_cast<char*>(&numConsts[i]), sizeof(double));
    }
    
    // Read user functions
    unsigned funcCount;
    file.read(reinterpret_cast<char*>(&funcCount), sizeof(funcCount));
    userFuncs.resize(funcCount);
    for (unsigned i = 0; i < funcCount; i++) {
        file.read(reinterpret_cast<char*>(&userFuncs[i].address), sizeof(unsigned));
        file.read(reinterpret_cast<char*>(&userFuncs[i].localSize), sizeof(unsigned));
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        userFuncs[i].id = std::string(buffer);
        delete[] buffer;
    }
    
    // Read library functions
    unsigned libCount;
    file.read(reinterpret_cast<char*>(&libCount), sizeof(libCount));
    namedLibfuncs.resize(libCount);
    for (unsigned i = 0; i < libCount; i++) {
        unsigned len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        namedLibfuncs[i] = std::string(buffer);
        delete[] buffer;
    }
    
   // Read instructions
    unsigned codeSize;
    file.read(reinterpret_cast<char*>(&codeSize), sizeof(codeSize));
    code.resize(codeSize);
    for (unsigned i = 0; i < codeSize; i++) {
        // Read opcode as unsigned char first
        unsigned char op;
        file.read(reinterpret_cast<char*>(&op), sizeof(unsigned char));
        code[i].opcode = static_cast<avm_opcode>(op);
        
        // Read each field individually
        file.read(reinterpret_cast<char*>(&code[i].result.type), sizeof(unsigned char));
        file.read(reinterpret_cast<char*>(&code[i].result.val), sizeof(unsigned));
        
        file.read(reinterpret_cast<char*>(&code[i].arg1.type), sizeof(unsigned char));
        file.read(reinterpret_cast<char*>(&code[i].arg1.val), sizeof(unsigned));
        
        file.read(reinterpret_cast<char*>(&code[i].arg2.type), sizeof(unsigned char));
        file.read(reinterpret_cast<char*>(&code[i].arg2.val), sizeof(unsigned));
        
        file.read(reinterpret_cast<char*>(&code[i].srcLine), sizeof(unsigned));
    }
    
    // Read global variables count
    file.read(reinterpret_cast<char*>(&totalGlobals), sizeof(totalGlobals));
    
    file.close();
    
   
    top = AVM_STACKSIZE - totalGlobals - 1;
    topsp = top;
        for (unsigned i = 0; i < AVM_STACKSIZE; i++) {
        stack[i].type = undef_m;
    }
    
    return true;
}

avm_memcell* AlphaVM::translate_operand(vmarg* arg, avm_memcell* reg) {
    switch (arg->type) {
        case 0:
            return nullptr;
        case 1:  // global_a
            return &stack[AVM_STACKSIZE - 1 - arg->val];
            
        case 2:  // formal_a
            return &stack[topsp + AVM_STACKENV_SIZE + 1 + arg->val];
            
        case 3:  // local_a
            return &stack[topsp - arg->val];
            
        case 4:  // number_a
            reg->type = number_m;
            reg->data.numVal = numConsts[arg->val];
            return reg;
            
        case 5:  // string_a
            reg->type = string_m;
            reg->data.strVal = strdup(stringConsts[arg->val].c_str());
            return reg;
            
        case 6:  // bool_a
            reg->type = bool_m;
            reg->data.boolVal = arg->val;
            return reg;
            
        case 7:  // nil_a
            reg->type = nil_m;
            return reg;
            
        case 8:  // userfunc_a
            reg->type = userfunc_m;
            reg->data.funcVal = arg->val;
            return reg;
            
        case 9:  // libfunc_a
            reg->type = libfunc_m;
            reg->data.libfuncVal = strdup(namedLibfuncs[arg->val].c_str());
            return reg;
            
        case 10:  // retval_a
            return &retval;
            
        default:
            assert(0);
            return nullptr;
    }
}

void AlphaVM::avm_memcellclear(avm_memcell* m) {
    if (m->type == string_m) {
        free(m->data.strVal);
    } else if (m->type == table_m) {
        m->data.tableVal->decRefCounter();
    } else if (m->type == libfunc_m) {
        free(m->data.libfuncVal);
    }
    m->type = undef_m;
}

void AlphaVM::avm_assign(avm_memcell* lv, avm_memcell* rv) {
    if (lv == rv) return;
    
    if (lv->type == table_m && rv->type == table_m && 
        lv->data.tableVal == rv->data.tableVal) return;
    
    if (rv->type == undef_m) {
        avm_warning("assigning from 'undef' content!");
    }
    
    avm_memcellclear(lv);
    
    memcpy(lv, rv, sizeof(avm_memcell));
    
    // Handle reference counting
    if (lv->type == string_m) {
        lv->data.strVal = strdup(rv->data.strVal);
    } else if (lv->type == table_m) {
        lv->data.tableVal->incRefCounter();
    } else if (lv->type == libfunc_m) {
        lv->data.libfuncVal = strdup(rv->data.libfuncVal);
    }
}

void AlphaVM::execute_assign() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp;
    avm_memcell* rv = translate_operand(&code[pc].arg1, &tmp);
    
    avm_assign(lv, rv);
    
    // Clean up temporary if it was a string or libfunc
    if ((&tmp == rv) && (tmp.type == string_m || tmp.type == libfunc_m)) {
        avm_memcellclear(&tmp);
    }
}

// Arithmetic operations
static double add_impl(double x, double y) { return x + y; }
static double sub_impl(double x, double y) { return x - y; }
static double mul_impl(double x, double y) { return x * y; }
static double div_impl(double x, double y) { 
    if (y == 0) {
        std::cerr << "Runtime error: Division by zero!" << std::endl;
        exit(1);
    }
    return x / y; 
}
static double mod_impl(double x, double y) {
    long long a = static_cast<long long>(x);
    long long b = static_cast<long long>(y);
    if (!b) {
        std::cerr << "Runtime error: Modulo by zero!" << std::endl;
        exit(1);
    }
    return static_cast<double>(a % b);
}
void AlphaVM::execute_arithmetic(arithmetic_func_t op) {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    if (rv1->type != number_m || rv2->type != number_m) {
    avm_error("not a number in arithmetic!");
    std::cerr << "Bad types: rv1=" << rv1->type << ", rv2=" << rv2->type
              << " at line " << currLine << std::endl;
    avm_memcellclear(lv);
    return;
}
    assert(lv && rv1 && rv2);
    
    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in arithmetic!");
        avm_memcellclear(lv);
    } else {
        avm_memcellclear(lv);
        lv->type = number_m;
        lv->data.numVal = (*op)(rv1->data.numVal, rv2->data.numVal);
    }
}

void AlphaVM::execute_add() { execute_arithmetic(add_impl); }
void AlphaVM::execute_sub() { execute_arithmetic(sub_impl); }
void AlphaVM::execute_mul() { execute_arithmetic(mul_impl); }
void AlphaVM::execute_div() { execute_arithmetic(div_impl); }
void AlphaVM::execute_mod() { execute_arithmetic(mod_impl); }

void AlphaVM::execute_uminus() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp;
    avm_memcell* rv = translate_operand(&code[pc].arg1, &tmp);
    
    assert(lv && rv);
    
    if (rv->type != number_m) {
        avm_error("not a number in uminus!");
    } else {
        avm_memcellclear(lv);
        lv->type = number_m;
        lv->data.numVal = -rv->data.numVal;
    }
}

bool AlphaVM::avm_tobool(avm_memcell* m) {
    assert(m);
    switch (m->type) {
        case number_m: return m->data.numVal != 0;
        case string_m: return strlen(m->data.strVal) != 0;
        case bool_m: return m->data.boolVal;
        case table_m: return true;
        case userfunc_m: return true;
        case libfunc_m: return true;
        case nil_m: return false;
        case undef_m: 
            avm_error("'undef' cannot be converted to bool!");
            return false;
        default:
            assert(0);
            return false;
    }
}

std::string AlphaVM::avm_tostring(avm_memcell* m) {
    assert(m);

    switch (m->type) {
        case number_m: {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(3) << m->data.numVal;
            return oss.str();
        }
        case string_m: {
            std::string s(m->data.strVal);

            // 1. strip the surrounding quotes, if any
            if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
                s = s.substr(1, s.size() - 2);

            // 2. un-escape common sequences \n \t \" 
            std::string out;
            for (size_t i = 0; i < s.size(); ++i) {
                if (s[i] == '\\' && i + 1 < s.size()) {
                    switch (s[++i]) {
                        case 'n':  out.push_back('\n'); break;
                        case 't':  out.push_back('\t'); break;
                        case '\\': out.push_back('\\'); break;
                        case '"':  out.push_back('"');  break;
                        default:   out.push_back(s[i]); break;
                    }
                } else {
                    out.push_back(s[i]);
                }
            }
            return out;
        }
        case bool_m:
            return m->data.boolVal ? "true" : "false";
        case table_m: {
            std::ostringstream oss;
            oss << "table[" << m->data.tableVal << "]";
            return oss.str();
        }
        case userfunc_m: {
            std::ostringstream oss;
            oss << "userfunc:" << userFuncs[m->data.funcVal].id;
            return oss.str();
        }
        case libfunc_m:
            return std::string("libfunc:") + m->data.libfuncVal;
        case nil_m:
            return "nil";
        case undef_m:
            return "undef";
        default:
            assert(0);
            return "";
    }
}

void AlphaVM::execute_jeq() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    bool result = false;
    
    if (rv1->type == undef_m || rv2->type == undef_m) {
        avm_error("'undef' involved in equality!");
    } else if (rv1->type == nil_m || rv2->type == nil_m) {
        result = (rv1->type == nil_m && rv2->type == nil_m);
    } else if (rv1->type == bool_m || rv2->type == bool_m) {
        result = (avm_tobool(rv1) == avm_tobool(rv2));
    } else if (rv1->type != rv2->type) {
        avm_error("equality between different types!");
    } else {
        switch (rv1->type) {
            case number_m:
                result = (rv1->data.numVal == rv2->data.numVal);
                break;
            case string_m:
                result = (strcmp(rv1->data.strVal, rv2->data.strVal) == 0);
                break;
            case table_m:
                result = (rv1->data.tableVal == rv2->data.tableVal);
                break;
            case userfunc_m:
                result = (rv1->data.funcVal == rv2->data.funcVal);
                break;
            case libfunc_m:
                result = (strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal) == 0);
                break;
            default:
                assert(0);
        }
    }
    
    if (!executionFinished && result) {
        pc = code[pc].result.val;
    }
}

void AlphaVM::execute_jne() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    bool result = false;
    
    if (rv1->type == undef_m || rv2->type == undef_m) {
        avm_error("'undef' involved in inequality!");
    } else if (rv1->type == nil_m || rv2->type == nil_m) {
        result = !(rv1->type == nil_m && rv2->type == nil_m);
    } else if (rv1->type == bool_m || rv2->type == bool_m) {
        result = (avm_tobool(rv1) != avm_tobool(rv2));
    } else if (rv1->type != rv2->type) {
        avm_error("inequality between different types!");
    } else {
        switch (rv1->type) {
            case number_m:
                result = (rv1->data.numVal != rv2->data.numVal);
                break;
            case string_m:
                result = (strcmp(rv1->data.strVal, rv2->data.strVal) != 0);
                break;
            case table_m:
                result = (rv1->data.tableVal != rv2->data.tableVal);
                break;
            case userfunc_m:
                result = (rv1->data.funcVal != rv2->data.funcVal);
                break;
            case libfunc_m:
                result = (strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal) != 0);
                break;
            default:
                assert(0);
        }
    }
    
    if (!executionFinished && result) {
        pc = code[pc].result.val;
    }
}

// Comparison operations
void AlphaVM::execute_jle() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in comparison!");
    } else {
        if (!executionFinished && rv1->data.numVal <= rv2->data.numVal) {
            pc = code[pc].result.val;
        }
    }
}

void AlphaVM::execute_jge() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in comparison!");
    } else {
        if (!executionFinished && rv1->data.numVal >= rv2->data.numVal) {
            pc = code[pc].result.val;
        }
    }
}

void AlphaVM::execute_jlt() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in comparison!");
    } else {
        if (!executionFinished && rv1->data.numVal < rv2->data.numVal) {
            pc = code[pc].result.val;
        }
    }
}

void AlphaVM::execute_jgt() {
    assert(code[pc].result.type == 0);  // label_a
    
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in comparison!");
    } else {
        if (!executionFinished && rv1->data.numVal > rv2->data.numVal) {
            pc = code[pc].result.val;
        }
    }
}

void AlphaVM::execute_jump() {
    assert(code[pc].result.type == 0);  // label_a
    pc = code[pc].result.val;
}

void AlphaVM::execute_and() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    assert(lv && rv1 && rv2);
    
    bool b1 = avm_tobool(rv1);
    bool b2 = avm_tobool(rv2);
    
    avm_memcellclear(lv);
    lv->type = bool_m;
    lv->data.boolVal = b1 && b2;
}

void AlphaVM::execute_or() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp1, tmp2;
    avm_memcell* rv1 = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* rv2 = translate_operand(&code[pc].arg2, &tmp2);
    
    assert(lv && rv1 && rv2);
    
    bool b1 = avm_tobool(rv1);
    bool b2 = avm_tobool(rv2);
    
    avm_memcellclear(lv);
    lv->type = bool_m;
    lv->data.boolVal = b1 || b2;
}

void AlphaVM::execute_not() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp;
    avm_memcell* rv = translate_operand(&code[pc].arg1, &tmp);
    
    assert(lv && rv);
    
    bool b = avm_tobool(rv);
    
    avm_memcellclear(lv);
    lv->type = bool_m;
    lv->data.boolVal = !b;
}

// Function calls
void AlphaVM::avm_dec_top() {
    if (!top) {
        avm_error("stack overflow");
        executionFinished = true;
    } else {
        --top;
    }
}

void AlphaVM::avm_push_envvalue(unsigned val) {
    
    
              
    stack[top].type = number_m;
    stack[top].data.numVal = val;
    avm_dec_top();
}
/* vm/avm.cpp  ------------------------------------ */
void AlphaVM::avm_restore_environment() {
    /* read the 4-word header that starts at topsp */
    unsigned savedNumActuals = avm_get_envvalue(topsp + AVM_NUMACTUALS_OFFSET);
    unsigned savedPC         = avm_get_envvalue(topsp + AVM_SAVEDPC_OFFSET);
    unsigned savedTOP        = avm_get_envvalue(topsp + AVM_SAVEDTOP_OFFSET);
    unsigned savedTOPSP      = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);

    top   = savedTOP;
    pc    = savedPC;
    topsp = savedTOPSP;
    totalActuals = 0;                 // ready for the next call
}

void AlphaVM::avm_callsaveenvironment() {
    unsigned oldTop   = top;
    unsigned oldTopsp = topsp;

    /* 1 */ avm_push_envvalue(totalActuals);
    /* 2 */ avm_push_envvalue(pc + 1);
    /* 3 */ avm_push_envvalue(oldTop);
    /* 4 */ avm_push_envvalue(oldTopsp);

    topsp        = top;     // header starts exactly at new topsp
    totalActuals = 0;
}


unsigned AlphaVM::avm_get_envvalue(unsigned i) {
    
    
    
    if (stack[i].type != number_m) {
        std::cerr << "ERROR: Expected number_m but found type " << stack[i].type << std::endl;
        // Print stack around this position
        for (unsigned j = i-2; j <= i+2 && j >= 0 && j < AVM_STACKSIZE; j++) {
            std::cerr << "  stack[" << j << "] type=" << stack[j].type << std::endl;
        }
    }
    
    assert(stack[i].type == number_m);
    
    unsigned val = (unsigned)stack[i].data.numVal;
    assert(stack[i].data.numVal == ((double)val));
    
    return val;
}

void AlphaVM::execute_call() {
    avm_memcell  tmp;
    avm_memcell* func = translate_operand(&code[pc].arg1, &tmp);
    assert(func);

    /* push the four–word header */
    avm_callsaveenvironment();

    switch (func->type) {

    /* -------------------------------------------------- */
    case userfunc_m:                          // user-defined function
        pc = userFuncs[func->data.funcVal].address;
        assert(code[pc].opcode == funcenter_v);
        return;                               // funcexit will restore
    /* -------------------------------------------------- */
    case libfunc_m: {
        auto it = libFuncs.find(func->data.libfuncVal);
        if (it == libFuncs.end())
            avm_error(std::string("unsupported lib func '") +
                    func->data.libfuncVal + "' called!");
        else {
            (this->*(it->second))();      // run the lib function
            if (!executionFinished)
                execute_funcexit();       // <- restores env **once** and cleans
        }
        return;
    }

    /* -------------------------------------------------- */
    default:                                  // every other type is an error
        avm_error("call: cannot bind '" + avm_tostring(func) + "' to function!");
    }
}



void AlphaVM::execute_pusharg() {
    avm_memcell tmp;
    avm_memcell* arg = translate_operand(&code[pc].arg1, &tmp);
    assert(arg);
    
    
    
    avm_assign(&stack[top], arg);
    ++totalActuals;
    avm_dec_top();
    
}
void AlphaVM::execute_funcenter() {
    avm_memcell tmp;
    avm_memcell* func = translate_operand(&code[pc].arg1, &tmp);
    assert(func);
    assert(func->type == userfunc_m);
    
    totalActuals = 0;
    userfunc* funcInfo = &userFuncs[func->data.funcVal];
    topsp = top;
    top = top - funcInfo->localSize;
}

void AlphaVM::execute_funcexit() {
    avm_restore_environment();
}


// Table operations
void AlphaVM::execute_newtable() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    assert(lv);
    
    avm_memcellclear(lv);
    
    lv->type = table_m;
    lv->data.tableVal = new avm_table();
    lv->data.tableVal->incRefCounter();
}

avm_memcell* AlphaVM::avm_tablegetelem(avm_table* table, avm_memcell* key) {
    assert(table && key);
    
    avm_table_bucket** buckets = nullptr;
    unsigned index = 0;
    
    if (key->type == string_m) {
        buckets = table->strIndexed;
        index = hashString(key->data.strVal);
    } else if (key->type == number_m) {
        buckets = table->numIndexed;
        index = hashNumber(key->data.numVal);
    } else {
        avm_error("illegal table key type!");
        return nullptr;
    }
    
    avm_table_bucket* bucket = buckets[index];
    while (bucket) {
        if (key->type == string_m && bucket->key->type == string_m &&
            strcmp(key->data.strVal, bucket->key->data.strVal) == 0) {
            return bucket->value;
        } else if (key->type == number_m && bucket->key->type == number_m &&
                   key->data.numVal == bucket->key->data.numVal) {
            return bucket->value;
        }
        bucket = bucket->next;
    }
    
    return nullptr;
}

void AlphaVM::avm_tablesetelem(avm_table* table, avm_memcell* key, avm_memcell* value) {
    assert(table && key);
    
    avm_table_bucket** buckets = nullptr;
    unsigned index = 0;
    
    if (key->type == string_m) {
        buckets = table->strIndexed;
        index = hashString(key->data.strVal);
    } else if (key->type == number_m) {
        buckets = table->numIndexed;
        index = hashNumber(key->data.numVal);
    } else {
        avm_error("illegal table key type!");
        return;
    }
    
    avm_table_bucket* bucket = buckets[index];
    while (bucket) {
        if ((key->type == string_m && bucket->key->type == string_m &&
             strcmp(key->data.strVal, bucket->key->data.strVal) == 0) ||
            (key->type == number_m && bucket->key->type == number_m &&
             key->data.numVal == bucket->key->data.numVal)) {
            // Update existing value
            avm_assign(bucket->value, value);
            return;
        }
        bucket = bucket->next;
    }
    
    // Create new bucket
    bucket = new avm_table_bucket();
    bucket->key = new avm_memcell();
    bucket->value = new avm_memcell();
    bucket->next = buckets[index];
    
    avm_assign(bucket->key, key);
    avm_assign(bucket->value, value);
    
    buckets[index] = bucket;
    table->total++;
}

void AlphaVM::execute_tablegetelem() {
    avm_memcell* lv = translate_operand(&code[pc].result, nullptr);
    avm_memcell tmp1, tmp2;
    avm_memcell* t = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* i = translate_operand(&code[pc].arg2, &tmp2);
    
    assert(lv && t && i);
    
    if (t->type != table_m) {
        avm_error("illegal use of type as table!");
    } else {
        avm_memcell* content = avm_tablegetelem(t->data.tableVal, i);
        if (content) {
            avm_assign(lv, content);
        } else {
            avm_memcellclear(lv);
            lv->type = nil_m;
        }
    }
}

void AlphaVM::execute_tablesetelem() {
    avm_memcell tmp1, tmp2, tmp3;
    avm_memcell* t = translate_operand(&code[pc].arg1, &tmp1);
    avm_memcell* i = translate_operand(&code[pc].arg2, &tmp2);
    avm_memcell* c = translate_operand(&code[pc].result, &tmp3);
    
    assert(t && i && c);
    
    if (t->type != table_m) {
        avm_error("illegal use of type as table!");
    } else {
        avm_tablesetelem(t->data.tableVal, i, c);
    }
}

void AlphaVM::execute_nop() {
    // No operation
}


unsigned AlphaVM::avm_totalactuals() {
    
    return avm_get_envvalue(topsp + AVM_NUMACTUALS_OFFSET);
}
// Library functions implementation
void AlphaVM::libfunc_print() {
    unsigned n = avm_totalactuals();
    for (int i = int(n) - 1; i >= 0; --i) {
        avm_memcell* arg = &stack[topsp + AVM_STACKENV_SIZE + 1 + i];
        std::cout << avm_tostring(arg);
    }
    std::cout.flush();          // keep behaviour identical to Alpha
    avm_memcellclear(&retval);  // print returns nil
    retval.type = nil_m;
}


void AlphaVM::libfunc_typeof() {
    unsigned n = avm_totalactuals();
    if (n != 1) {
        avm_error("one argument (not " + std::to_string(n) + ") expected in 'typeof'!");
    } else {
        avm_memcellclear(&retval);
        retval.type = string_m;
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        
        switch (v->type) {
            case number_m: retval.data.strVal = strdup("number"); break;
            case string_m: retval.data.strVal = strdup("string"); break;
            case bool_m: retval.data.strVal = strdup("bool"); break;
            case table_m: retval.data.strVal = strdup("table"); break;
            case userfunc_m: retval.data.strVal = strdup("userfunc"); break;
            case libfunc_m: retval.data.strVal = strdup("libfunc"); break;
            case nil_m: retval.data.strVal = strdup("nil"); break;
            case undef_m: retval.data.strVal = strdup("undef"); break;
            default: assert(0);
        }
    }
}

void AlphaVM::libfunc_totalarguments() {
    unsigned p_topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
    avm_memcellclear(&retval);
    
    if (!p_topsp) {
        retval.type = nil_m;
    } else {
        retval.type = number_m;
        retval.data.numVal = avm_get_envvalue(p_topsp + AVM_NUMACTUALS_OFFSET);
    }
}

void AlphaVM::libfunc_argument() {
    unsigned n =  avm_totalactuals();
    if (n != 1) {
        avm_error("one argument (not " + std::to_string(n) + ") expected in 'argument'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != number_m) {
            avm_error("argument of 'argument' must be a number!");
        } else {
            unsigned p_topsp = avm_get_envvalue(topsp + AVM_STACKENV_SIZE - 3);
            if (!p_topsp) {
                avm_memcellclear(&retval);
                retval.type = nil_m;
            } else {
                unsigned p_totalActuals = avm_get_envvalue(p_topsp + AVM_STACKENV_SIZE - 4);
                unsigned index = (unsigned)v->data.numVal;
                if (index >= p_totalActuals) {
                    avm_memcellclear(&retval);
                    retval.type = nil_m;
                } else {
                    avm_assign(&retval, &stack[p_topsp + AVM_STACKENV_SIZE + 1 + index]);
                }
            }
        }
    }
}

void AlphaVM::libfunc_input() {
    std::string input;
    std::getline(std::cin, input);
    
    avm_memcellclear(&retval);
    
    // Try to parse as number
    char* endptr;
    double num = strtod(input.c_str(), &endptr);
    if (*endptr == '\0' && !input.empty()) {
        retval.type = number_m;
        retval.data.numVal = num;
    } else {
        retval.type = string_m;
        retval.data.strVal = strdup(input.c_str());
    }
}

void AlphaVM::libfunc_objectmemberkeys() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'objectmemberkeys'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != table_m) {
            avm_error("argument of 'objectmemberkeys' must be a table!");
        } else {
            avm_memcellclear(&retval);
            retval.type = table_m;
            retval.data.tableVal = new avm_table();
            retval.data.tableVal->incRefCounter();
            
            unsigned index = 0;
            avm_table* t = v->data.tableVal;
            
            // Iterate through string-indexed elements
            for (int i = 0; i < 211; i++) {
                avm_table_bucket* bucket = t->strIndexed[i];
                while (bucket) {
                    avm_memcell key;
                    key.type = number_m;
                    key.data.numVal = index++;
                    avm_tablesetelem(retval.data.tableVal, &key, bucket->key);
                    bucket = bucket->next;
                }
            }
            
            // Iterate through number-indexed elements
            for (int i = 0; i < 211; i++) {
                avm_table_bucket* bucket = t->numIndexed[i];
                while (bucket) {
                    avm_memcell key;
                    key.type = number_m;
                    key.data.numVal = index++;
                    avm_tablesetelem(retval.data.tableVal, &key, bucket->key);
                    bucket = bucket->next;
                }
            }
        }
    }
}

void AlphaVM::libfunc_objecttotalmembers() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'objecttotalmembers'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != table_m) {
            avm_error("argument of 'objecttotalmembers' must be a table!");
        } else {
            avm_memcellclear(&retval);
            retval.type = number_m;
            retval.data.numVal = v->data.tableVal->total;
        }
    }
}

void AlphaVM::libfunc_objectcopy() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'objectcopy'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != table_m) {
            avm_error("argument of 'objectcopy' must be a table!");
        } else {
            // Deep copy of table
            avm_memcellclear(&retval);
            retval.type = table_m;
            retval.data.tableVal = new avm_table();
            retval.data.tableVal->incRefCounter();
            
            avm_table* src = v->data.tableVal;
            avm_table* dst = retval.data.tableVal;
            
            // Copy string-indexed elements
            for (int i = 0; i < 211; i++) {
                avm_table_bucket* bucket = src->strIndexed[i];
                while (bucket) {
                    avm_tablesetelem(dst, bucket->key, bucket->value);
                    bucket = bucket->next;
                }
            }
            
            // Copy number-indexed elements
            for (int i = 0; i < 211; i++) {
                avm_table_bucket* bucket = src->numIndexed[i];
                while (bucket) {
                    avm_tablesetelem(dst, bucket->key, bucket->value);
                    bucket = bucket->next;
                }
            }
        }
    }
}

void AlphaVM::libfunc_strtonum() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'strtonum'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != string_m) {
            avm_error("argument of 'strtonum' must be a string!");
        } else {
            char* endptr;
            double num = strtod(v->data.strVal, &endptr);
            avm_memcellclear(&retval);
            if (*endptr == '\0') {
                retval.type = number_m;
                retval.data.numVal = num;
            } else {
                retval.type = nil_m;
            }
        }
    }
}

void AlphaVM::libfunc_sqrt() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'sqrt'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != number_m) {
            avm_error("argument of 'sqrt' must be a number!");
        } else {
            avm_memcellclear(&retval);
            retval.type = number_m;
            retval.data.numVal = sqrt(v->data.numVal);
        }
    }
}

void AlphaVM::libfunc_cos() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'cos'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != number_m) {
            avm_error("argument of 'cos' must be a number!");
        } else {
            avm_memcellclear(&retval);
            retval.type = number_m;
            retval.data.numVal = cos(v->data.numVal);
        }
    }
}

void AlphaVM::libfunc_sin() {
    unsigned n = totalActuals;
    if (n != 1) {
        avm_error("one argument expected in 'sin'!");
    } else {
        avm_memcell* v = &stack[topsp + AVM_STACKENV_SIZE + 1];
        if (v->type != number_m) {
            avm_error("argument of 'sin' must be a number!");
        } else {
            avm_memcellclear(&retval);
            retval.type = number_m;
            retval.data.numVal = sin(v->data.numVal);
        }
    }
}

// Error handling
void AlphaVM::avm_error(const std::string& msg) {
    std::cerr << "Runtime error: " << msg << " (line " << currLine << ")" << std::endl;
    executionFinished = true;
}

void AlphaVM::avm_warning(const std::string& msg) {
    std::cerr << "Warning: " << msg << " (line " << currLine << ")" << std::endl;
}

// Execution
void AlphaVM::execute_cycle() {
    if (executionFinished) return;
    
    if (pc >= code.size()) {
        executionFinished = true;
        return;
    }
    
    instruction* instr = &code[pc];
    assert(instr->opcode >= assign_v && instr->opcode <= nop_v);
      

    
    currLine = instr->srcLine;
    unsigned oldPC = pc;
    
    typedef void (AlphaVM::*execute_func_t)();
    static execute_func_t executeFuncs[] = {
        &AlphaVM::execute_assign,
        &AlphaVM::execute_add,
        &AlphaVM::execute_sub,
        &AlphaVM::execute_mul,
        &AlphaVM::execute_div,
        &AlphaVM::execute_mod,
        &AlphaVM::execute_uminus,
        &AlphaVM::execute_and,
        &AlphaVM::execute_or,
        &AlphaVM::execute_not,
        &AlphaVM::execute_jeq,
        &AlphaVM::execute_jne,
        &AlphaVM::execute_jle,
        &AlphaVM::execute_jge,
        &AlphaVM::execute_jlt,
        &AlphaVM::execute_jgt,
        &AlphaVM::execute_jump,
        &AlphaVM::execute_call,
        &AlphaVM::execute_pusharg,
        &AlphaVM::execute_funcenter,
        &AlphaVM::execute_funcexit,
        &AlphaVM::execute_newtable,
        &AlphaVM::execute_tablegetelem,
        &AlphaVM::execute_tablesetelem,
        &AlphaVM::execute_nop
    };
    
    (this->*executeFuncs[instr->opcode])();
    
    if (pc == oldPC) {
        pc++;
    }
}

void AlphaVM::run() {
    while (!executionFinished) {
        execute_cycle();
    }
}

// Debugging
void AlphaVM::printStack(int count) {
    std::cout << "=== Stack (top " << count << " elements) ===" << std::endl;
    unsigned start = (top + count < AVM_STACKSIZE) ? top : AVM_STACKSIZE - count;
    for (unsigned i = start; i <= top; i++) {
        std::cout << "[" << i << "] " << avm_tostring(&stack[i]) << std::endl;
    }
}

void AlphaVM::printInstruction(unsigned index) {
    if (index >= code.size()) return;
    
    instruction* instr = &code[index];
    const char* opcodeNames[] = {
        "assign", "add", "sub", "mul", "div", "mod",
        "uminus", "and", "or", "not", "jeq", "jne",
        "jle", "jge", "jlt", "jgt", "jump", "call",
        "pusharg", "funcenter", "funcexit", "newtable",
        "tablegetelem", "tablesetelem", "nop"
    };
    
    std::cout << index << ": " << opcodeNames[instr->opcode];
    std::cout << " (line " << instr->srcLine << ")" << std::endl;
}