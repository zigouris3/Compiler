#ifndef SYMTABLE_H
#define SYMTABLE_H

#include <iostream>    // For debugging, printing, etc.
#include <string>      // For std::string
#include <unordered_map> // For hash-based symbol table storage
#include <vector>      // For storing lists of symbols
#include <set>         // For storing library function names

// Types of symbols as specified in the assignment
enum class SymbolType { 
    GLOBAL_VAR,    // Variables in global scope
    LOCAL_VAR,     // Variables in local scope
    FORMAL_ARG,    // Function formal arguments
    USER_FUNC,     // User-defined functions
    LIB_FUNC       // Library functions
};

struct Symbol {
    std::string name;       // Symbol name
    SymbolType type;        // Type of symbol
    unsigned int line;      // Line of definition (first appearance)
    int scopeLevel;         // Scope level (0 is global)
    bool isActive;          // Is the symbol active in current scope
    
    Symbol(std::string n, SymbolType t, unsigned int ln, int sl)
        : name(n), type(t), line(ln), scopeLevel(sl), isActive(true) {}
};

class SymbolTable {
    private:
        std::vector<std::unordered_map<std::string, Symbol>> scopeStack;  // Stack of scopes
        std::vector<bool> isFunctionScope;  // Tracks which scopes are function scopes
        std::set<std::string> libFunctions; // Set of library function names
        unsigned int currentLine;           // Current line being processed
        
    public:
        SymbolTable() : currentLine(1) {
            enterScope(false);  // Start with a global scope (not a function scope)
            initializeLibFunctions();
        }
        
        // Initialize standard library functions
        void initializeLibFunctions() {
            // Library functions specified in the PDF
            const std::vector<std::string> stdLibFuncs = {
                "print", "input", "objectmemberkeys", "objecttotalmembers",
                "objectcopy", "totalarguments", "argument", "typeof",
                "strtonum", "sqrt", "cos", "sin"
            };
            
            for (const auto& funcName : stdLibFuncs) {
                // Insert library functions in the global scope with line 0
                scopeStack[0][funcName] = Symbol(funcName, SymbolType::LIB_FUNC, 0, 0);
                libFunctions.insert(funcName);
            }
        }
        
        // Set current line number (called by parser when processing tokens)
        void setCurrentLine(unsigned int lineNum) {
            currentLine = lineNum;
        }
        
        // Enter a new scope (push a new symbol map)
        void enterScope(bool isFunction = false) {
            scopeStack.push_back({});
            isFunctionScope.push_back(isFunction);
        }
        
        // Exit the current scope (pop the last symbol map)
        void exitScope() {
            if (!scopeStack.empty()) {
                // Mark all symbols in this scope as inactive
                for (auto& pair : scopeStack.back()) {
                    pair.second.isActive = false;
                }
                
                scopeStack.pop_back();
                isFunctionScope.pop_back();
            }
        }
        
        // Check if a name is a library function
        bool isLibraryFunction(const std::string& name) const {
            return libFunctions.find(name) != libFunctions.end();
        }
        
        // Insert a global variable
        bool insertGlobalVar(const std::string& name) {
            // Only insert in global scope (scope 0)
            if (scopeStack.size() != 1) {
                return false;
            }
            
            // Check if already exists in current scope
            if (scopeStack[0].find(name) != scopeStack[0].end()) {
                return false;  // Symbol already exists in the global scope
            }
            
            // Check if name collides with a library function
            if (isLibraryFunction(name)) {
                return false;  // Collision with library function
            }
            
            scopeStack[0][name] = Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0);
            return true;
        }
        
        // Insert a local variable
        bool insertLocalVar(const std::string& name) {
            // Check if already exists in current scope
            if (scopeStack.back().find(name) != scopeStack.back().end()) {
                return false;  // Symbol already exists in the current scope
            }
            
            // Check if name collides with a library function
            if (isLibraryFunction(name)) {
                return false;  // Collision with library function
            }
            
            // If we're in global scope, it's a global variable
            if (scopeStack.size() == 1) {
                scopeStack[0][name] = Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0);
            } else {
                scopeStack.back()[name] = Symbol(name, SymbolType::LOCAL_VAR, currentLine, scopeStack.size() - 1);
            }
            
            return true;
        }
        
        // Insert a function formal argument
        bool insertFormalArg(const std::string& name) {
            // Must be in a function scope
            if (scopeStack.empty() || !isFunctionScope.back()) {
                return false;
            }
            
            // Check if already exists in current scope
            if (scopeStack.back().find(name) != scopeStack.back().end()) {
                return false;  // Symbol already exists in the current scope
            }
            
            // Check if name collides with a library function
            if (isLibraryFunction(name)) {
                return false;  // Collision with library function
            }
            
            scopeStack.back()[name] = Symbol(name, SymbolType::FORMAL_ARG, currentLine, scopeStack.size() - 1);
            return true;
        }
        
        // Insert a user-defined function
        bool insertFunction(const std::string& name) {
            // Check if already exists in current scope
            if (scopeStack.back().find(name) != scopeStack.back().end()) {
                return false;  // Symbol already exists in the current scope
            }
            
            // Check if name collides with a library function
            if (isLibraryFunction(name)) {
                return false;  // Collision with library function
            }
            
            scopeStack.back()[name] = Symbol(name, SymbolType::USER_FUNC, currentLine, scopeStack.size() - 1);
            return true;
        }
        
        // Check if a variable can be accessed from the current scope
        bool isAccessible(const Symbol* symbol) {
            if (!symbol || !symbol->isActive) return false;
            
            // Global variables and library functions are always accessible
            if (symbol->type == SymbolType::GLOBAL_VAR || 
                symbol->type == SymbolType::LIB_FUNC) {
                return true;
            }
            
            // User functions are always accessible
            if (symbol->type == SymbolType::USER_FUNC) {
                return true;
            }
            
            // Variables in current scope are accessible
            if (symbol->scopeLevel == scopeStack.size() - 1) {
                return true;
            }
            
            // Handle the function boundary rule for local variables and formal args
            if (symbol->type == SymbolType::LOCAL_VAR || 
                symbol->type == SymbolType::FORMAL_ARG) {
                
                // Check if any function boundary exists between current scope and symbol's scope
                for (int i = symbol->scopeLevel + 1; i < scopeStack.size(); i++) {
                    if (isFunctionScope[i]) {
                        return false;  // Function boundary exists - cannot access
                    }
                }
            }
            
            return true;  // No function boundaries - variable is accessible
        }
        
        // Lookup a symbol by name (with different lookup modes)
        Symbol* lookup(const std::string& name, bool forceGlobal = false, bool localOnly = false) {
            // 1. If the lookup follows "::", force a global scope lookup
            if (forceGlobal) {
                // Check in the global scope (the first scope in the stack)
                auto& globalScope = scopeStack.front();
                if (globalScope.find(name) != globalScope.end()) {
                    return &globalScope[name];  // Found in global scope
                }
                return nullptr;  // Not found in global scope
            }
            
            // 2. If localOnly, only check the current scope
            if (localOnly) {
                auto& currentScope = scopeStack.back();
                if (currentScope.find(name) != currentScope.end()) {
                    return &currentScope[name];  // Found in current scope
                }
                return nullptr;  // Not found in current scope
            }
            
            // 3. Normal lookup: check current scope first
            auto& currentScope = scopeStack.back();
            if (currentScope.find(name) != currentScope.end()) {
                return &currentScope[name];  // Found in the current scope
            }
            
            // 4. Check in enclosing scopes
            for (int i = scopeStack.size() - 2; i >= 0; i--) {
                auto& scope = scopeStack[i];
                if (scope.find(name) != scope.end()) {
                    Symbol* sym = &scope[name];
                    
                    // Check if it's accessible based on function boundaries and symbol type
                    if (isAccessible(sym)) {
                        return sym;  // Found in an accessible enclosing scope
                    } else {
                        // Found but not accessible due to function boundary
                        return nullptr;
                    }
                }
            }
            
            // 5. Not found in any scope
            return nullptr;
        }
        
        // Check if a symbol can be used as an lvalue (assignable)
        bool canBeAssigned(const Symbol* symbol) {
            if (!symbol) return false;
            
            // Only variables and formal args can be assigned to, not functions
            return (symbol->type == SymbolType::GLOBAL_VAR || 
                    symbol->type == SymbolType::LOCAL_VAR || 
                    symbol->type == SymbolType::FORMAL_ARG);
        }
        
        // Get current scope level
        int getCurrentScopeLevel() const {
            return scopeStack.size() - 1;
        }
        
        // Check if current scope is a function scope
        bool isCurrentScopeFunctionScope() const {
            return !isFunctionScope.empty() && isFunctionScope.back();
        }
        
        // Print symbol table for debugging
        void print() const {
            std::cout << "Symbol Table:\n";
            std::cout << "--------------------------------------------------\n";
            std::cout << "Name\t\tType\t\tLine\tScope\tActive\n";
            std::cout << "--------------------------------------------------\n";
            
            for (size_t i = 0; i < scopeStack.size(); i++) {
                for (const auto& entry : scopeStack[i]) {
                    const Symbol& sym = entry.second;
                    std::string typeStr;
                    
                    switch (sym.type) {
                        case SymbolType::GLOBAL_VAR: typeStr = "Global Var"; break;
                        case SymbolType::LOCAL_VAR: typeStr = "Local Var"; break;
                        case SymbolType::FORMAL_ARG: typeStr = "Formal Arg"; break;
                        case SymbolType::USER_FUNC: typeStr = "User Func"; break;
                        case SymbolType::LIB_FUNC: typeStr = "Lib Func"; break;
                    }
                    
                    std::cout << sym.name << "\t\t" << typeStr << "\t\t"
                              << sym.line << "\t" << sym.scopeLevel << "\t"
                              << (sym.isActive ? "Yes" : "No") << "\n";
                }
            }
            std::cout << "--------------------------------------------------\n";
        }
};

#endif // SYMTABLE_H