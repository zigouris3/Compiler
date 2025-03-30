#ifndef SYMTABLE_H
#define SYMTABLE_H

#include <string>
#include <unordered_map>
#include <vector>
#include <set>

// Types of symbols as specified in the assignment
enum class SymbolType { 
    GLOBAL_VAR,    // Variables in global scope
    LOCAL_VAR,     // Variables in local scope
    FORMAL_ARG,    // Function formal arguments
    USER_FUNC,     // User-defined functions
    LIB_FUNC       // Library functions
};

struct Symbol {
    std::string name;
    SymbolType type;
    unsigned int line;
    int scopeLevel;
    bool isActive;
    bool isArg;
    
    Symbol();
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl);
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg);
};

class SymbolTable {
    private:
        std::vector<std::unordered_map<std::string, Symbol>> scopeStack;  // Stack of scopes
        std::vector<bool> isFunctionScope;  // Tracks which scopes are function scopes
        std::set<std::string> libFunctions; // Set of library function names
        unsigned int currentLine;           // Current line being processed
        int activeScope;                   // Tracks the current active scope level
        bool inArgumentEvaluation; // Add this flag
        
        
    public:
        SymbolTable();
        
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
        
        // Check if a symbol exists in the current scope
        bool existsInCurrentScope(const std::string& name);
        // Check if a symbol exists in a specific scope
        bool existsInScope(const std::string& name, int scope) const;
        // Get symbol type in current scope (if it exists)
        SymbolType getSymbolTypeInCurrentScope(const std::string& name);
        
        // Check if a variable can be accessed from the current scope
        bool isAccessible(const Symbol* symbol);
        
        // Lookup a symbol by name (with different lookup modes)
        Symbol* lookup(const std::string& name, bool forceGlobal = false, bool localOnly = false);
        Symbol* lookupAll(const std::string& name);
        // Check if a symbol can be used as an lvalue (assignable)
        bool canBeAssigned(const Symbol* symbol);
        
        // Get current scope level
        int getCurrentScopeLevel() const;
        
        // Check if current scope is a function scope
        bool isCurrentScopeFunctionScope() const;
        
        void setInArgumentEvaluation(bool value) { inArgumentEvaluation = value; }
        bool isInArgumentEvaluation() const { return inArgumentEvaluation; }
        // Add these to the public section of the SymbolTable class
        void setArgumentFlag(bool value);
        // Print symbol table for debugging
        void print() const;
};

#endif // SYMTABLE_H