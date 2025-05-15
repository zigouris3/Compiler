#ifndef SYMTABLE_H
#define SYMTABLE_H

#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include <map>
#include <iostream>
#include "context_tracker.h"

enum class SymbolType { 
    GLOBAL_VAR,    // Variables in global scope
    LOCAL_VAR,     // Variables in local scope
    FORMAL_ARG,    // Function formal arguments
    USER_FUNC,     // User-defined functions
    LIB_FUNC       // Library functions
};

enum scopespace_t {
    programvar,    // Global variables
    functionlocal, // Local variables
    formalarg,     // Function arguments
};

struct Symbol {
    std::string name;
    SymbolType type;
    unsigned int line;
    int scopeLevel;
    bool isActive;
    bool isArg;
    bool inFunc;
    int blockNum;
    scopespace_t space;
    unsigned offset;
    
    Symbol();
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc, int blockNum);
};

unsigned programVarOffset = 0;
unsigned functionLocalOffset = 0;
unsigned formalArgOffset = 0;
unsigned scopeSpaceCounter = 1;

scopespace_t currscopespace(void){
    if (scopeSpaceCounter == 1)
        return programvar;
    else
    if (scopeSpaceCounter % 2 == 0)
        return formalarg;
    else 
        return functionlocal;
    
}

unsigned currscopeoffset(void){
    if (currscopespace() == programvar)
        return programVarOffset;
    else if (currscopespace() == functionlocal)
        return functionLocalOffset;
    else
        return formalArgOffset;
}

void incurrscopeoffset(void){
   switch (currscopespace()) {
        case programvar:
            ++programVarOffset;
            break;
        case functionlocal:
            ++functionLocalOffset;
            break;
        case formalarg:
            ++formalArgOffset;
            break;
    }
}

void enterscopespace(void){
    ++scopeSpaceCounter;
}

void exitscopespace(void){
   if (scopeSpaceCounter > 1) {
        --scopeSpaceCounter;
    } else {
        std::cerr << "Error: Attempting to exit global scope." << std::endl;
    }
}

 void resetformalargoffset(void){
    formalArgOffset = 0;
}

void resetfunctionlocaloffset(void){
    functionLocalOffset = 0;
}

void resetcurrscopeoffsett(unsigned n){
    switch (currscopespace()) {
        case programvar:
            programVarOffset = n;
            break;
        case functionlocal:
            functionLocalOffset = n;
            break;
        case formalarg:
            formalArgOffset = n;
            break;
    }
}


class SymbolTable {
    private:
        std::vector<std::multimap<std::string, Symbol>> scopeStack;
        std::set<std::string> libFunctions; // Set of library function names
        unsigned int currentLine;           // Current line being processed
        int activeScope;                   // Tracks the current active scope level
        bool inArgumentEvaluation; // Flag for argument evaluation context
        ContextTracker& contextTracker;
        
    public:
         SymbolTable(ContextTracker& ct);
        
        // Initialize standard library functions
        void initializeLibFunctions();
        
        // Set current line number (called by parser when processing tokens)
        void setCurrentLine(unsigned int lineNum);
        
        // Enter a new scope (push a new symbol map)
        void enterScope(bool isFunction = false);
        
        // Exit the current scope (pop the last symbol map)
        void exitScope(bool isFunction = false);
        
        // Check if a name is a library function
        bool isLibraryFunction(const std::string& name) const;
        
        // Insert a global variable (assumes checks for existence and library function collision are done)
        bool insertGlobalVar(const std::string& name);
        
        // Insert a local variable (assumes checks for existence and library function collision are done)
        bool insertLocalVar(const std::string& name);
        
        // Insert a function formal argument (assumes checks for existence and library function collision are done)
        bool insertFormalArg(const std::string& name);
        
        // Insert a user-defined function (assumes checks for existence and library function collision are done)
        bool insertFunction(const std::string& name);

        // Check if a variable can be accessed from the current scope
        bool isAccessible(const Symbol* symbol);
        
        // Lookup a symbol by name (with different lookup modes)
        Symbol* lookup(const std::string& name, bool forceGlobal = false, bool localOnly = false);
        Symbol* lookupAll(const std::string& name);

        // Check if a symbol can be used as an lvalue (assignable)
        bool canBeAssigned(const Symbol* symbol);
        
        // Get current scope level
        int getCurrentScopeLevel() const;
        
        void setInArgumentEvaluation(bool value) { inArgumentEvaluation = value; }
        bool isInArgumentEvaluation() const { return inArgumentEvaluation; }

        // Set Argument flag for all symbols in the current scope
        void setArgumentFlag(bool value);

        // Print symbol table for debugging
        void print() const;
};

#endif // SYMTABLE_H
