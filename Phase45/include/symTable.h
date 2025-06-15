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
    unsigned int aux_quad_val;
    unsigned totalLocals;
    quad_list* returnExitList = nullptr;
    
    Symbol();
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc, int blockNum);
};

extern unsigned programVarOffset;
extern unsigned functionLocalOffset;
extern unsigned formalArgOffset;
extern unsigned scopeSpaceCounter;

scopespace_t currscopespace(void);
unsigned currscopeoffset(void);
void incurrscopeoffset(void);
void enterscopespace(void);
void exitscopespace(void);
void resetformalargoffset(void);
void resetfunctionlocaloffset(void);
void resetcurrscopeoffset(unsigned n);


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
        std::multimap<std::string, Symbol>& getScope(int scope) {
            return scopeStack[scope];
        }
        // Print symbol table for debugging
        void print() const;
};

#endif // SYMTABLE_H
