#include "symTable.h"
#include <iostream>

// Symbol constructor implementation
Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true) {}
// Add a default constructor (this is needed for std::unordered_map)
Symbol::Symbol()
    : name(""), type(SymbolType::GLOBAL_VAR), line(0), scopeLevel(0), isActive(true) {}

// SymbolTable constructor
SymbolTable::SymbolTable() : currentLine(1) {
    enterScope(false);  // Start with a global scope (not a function scope)
    initializeLibFunctions();
}

// Initialize standard library functions
void SymbolTable::initializeLibFunctions() {
    // Library functions specified in the PDF
    const std::vector<std::string> stdLibFuncs = {
        "print", "input", "objectmemberkeys", "objecttotalmembers",
        "objectcopy", "totalarguments", "argument", "typeof",
        "strtonum", "sqrt", "cos", "sin"
    };
    
    for (const auto& funcName : stdLibFuncs) {
        // Insert library functions in the global scope with line 0
        scopeStack[0].emplace(funcName, Symbol(funcName, SymbolType::LIB_FUNC, 0, 0));
        libFunctions.insert(funcName);
    }
}

// Set current line number (called by parser when processing tokens)
void SymbolTable::setCurrentLine(unsigned int lineNum) {
    currentLine = lineNum;
}

// Enter a new scope (push a new symbol map)
void SymbolTable::enterScope(bool isFunction) {
    scopeStack.push_back({});
    isFunctionScope.push_back(isFunction);
}

// Exit the current scope (pop the last symbol map)
void SymbolTable::exitScope() {
    if (!scopeStack.empty()) {
        // Mark all symbols in this scope as inactive
        for (auto& pair : scopeStack.back()) {
            pair.second.isActive = false;
        }
        
        scopeStack.pop_back();
        isFunctionScope.pop_back();
    }
}

bool SymbolTable::isLibraryFunction(const std::string& name) const {
    
    // Print all library functions for debugging
    for (const auto& func : libFunctions) {
        std::cout << func << " ";
    }
    std::cout << std::endl;
    
    bool result = libFunctions.find(name) != libFunctions.end();
    return result;
}

// Insert a global variable
bool SymbolTable::insertGlobalVar(const std::string& name) {
    // Only insert in global scope (scope 0)
    if (scopeStack.size() != 1) {
        return false;
    }
    
    // Create the new global variable
    scopeStack[0].emplace(name, Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0));
    return true;
}

// Insert a local variable
bool SymbolTable::insertLocalVar(const std::string& name) {
    // If we're in global scope, it's a global variable
    if (scopeStack.size() == 1) {
        scopeStack[0].emplace(name, Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0));
    } else {
        scopeStack.back().emplace(name, Symbol(name, SymbolType::LOCAL_VAR, currentLine, static_cast<int>(scopeStack.size()) - 1));
    }
    
    return true;
}

// Insert a function formal argument
bool SymbolTable::insertFormalArg(const std::string& name) {
    // Must be in a function scope
    if (scopeStack.empty() || !isFunctionScope.back()) {
        return false;
    }
    
    // Create the new formal argument
    scopeStack.back().emplace(name, Symbol(name, SymbolType::FORMAL_ARG, currentLine, static_cast<int>(scopeStack.size()) - 1));
    return true;
}

// Insert a user-defined function
bool SymbolTable::insertFunction(const std::string& name) {
    // Create the new function
    scopeStack.back().emplace(name, Symbol(name, SymbolType::USER_FUNC, currentLine, static_cast<int>(scopeStack.size()) - 1));
    return true;
}

// Check if a symbol exists in the current scope
bool SymbolTable::existsInCurrentScope(const std::string& name) {
    auto& currentScope = scopeStack.back();
    std::cout <<"exincurrscope name: "<<name<<std::endl;
    return currentScope.find(name) != currentScope.end();
}

// Get symbol type in current scope (if it exists)
SymbolType SymbolTable::getSymbolTypeInCurrentScope(const std::string& name) {
    auto& currentScope = scopeStack.back();
    std::cout <<"getsymboletableincurrscope name: "<<name<<std::endl;
    auto it = currentScope.find(name);
    if (it != currentScope.end()) {
        return it->second.type;
    }
    // Default if not found (should check existsInCurrentScope first)
    return SymbolType::GLOBAL_VAR;
}

// Check if a variable can be accessed from the current scope
bool SymbolTable::isAccessible(const Symbol* symbol) {
    if (!symbol || !symbol->isActive) return false;
    
    // Global variables and all functions are always accessible
    if (symbol->type == SymbolType::GLOBAL_VAR || 
        symbol->type == SymbolType::LIB_FUNC || 
        symbol->type == SymbolType::USER_FUNC) {
        return true;
    }
    
    // Current scope variables are accessible
    if (symbol->scopeLevel == static_cast<int>(scopeStack.size()) - 1) {
        return true;
    }
    
    // LOCAL_VAR and FORMAL_ARG need special handling
    if (symbol->type == SymbolType::LOCAL_VAR || 
        symbol->type == SymbolType::FORMAL_ARG) {
        
        // If we're in a function scope and trying to access variables from outside...
        if (isCurrentScopeFunctionScope()) {
            // For variables in outer scopes, they must be in scope 0 (global)
            // to be accessible from within a function
            if (symbol->scopeLevel != 0) {
                return false;
            }
        }
        
        // Even if not in a function scope, check for function boundaries
        for (int i = symbol->scopeLevel + 1; i < static_cast<int>(scopeStack.size()); i++) {
            if (isFunctionScope[i]) {
                return false;  // Function boundary exists - cannot access
            }
        }
    }
    
    return true;  // Passed all checks, variable is accessible
}

// Lookup a symbol by name (with different lookup modes)
Symbol* SymbolTable::lookup(const std::string& name, bool forceGlobal, bool localOnly) {
    try {
        // 1. If the lookup follows "::", force a global scope lookup
        if (forceGlobal) {
            // Check in the global scope (the first scope in the stack)
            auto& globalScope = scopeStack.front();
            auto it = globalScope.find(name);
            if (it != globalScope.end()) {
                return &(it->second);  // Found in global scope
            }
            return nullptr;  // Not found in global scope
        }
        
        // 2. If localOnly, only check the current scope
        if (localOnly) {
            auto& currentScope = scopeStack.back();
            auto it = currentScope.find(name);
            if (it != currentScope.end()) {
                return &(it->second);  // Found in current scope
            }
            return nullptr;  // Not found in current scope
        }
        
        // 3. Normal lookup: check current scope first
        auto& currentScope = scopeStack.back();
        auto it = currentScope.find(name);
        if (it != currentScope.end()) {
            return &(it->second);  // Found in the current scope
        }
        
        // 4. Check in enclosing scopes
        for (int i = static_cast<int>(scopeStack.size()) - 2; i >= 0; i--) {
            auto& scope = scopeStack[i];
            auto it = scope.find(name);
            if (it != scope.end()) {
                Symbol* sym = &(it->second);
                
                // Check if it's accessible based on function boundaries and symbol type
                bool accessible = isAccessible(sym);
                if (accessible) {
                    return sym;  // Found in an accessible enclosing scope
                } else {
                    // Found but not accessible due to function boundary
                    return nullptr;
                }
            }
        }
        
        // 5. Not found in any scope
        return nullptr;
    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION in lookup: " << e.what() << std::endl;
        return nullptr;
    } catch (...) {
        std::cerr << "UNKNOWN EXCEPTION in lookup" << std::endl;
        return nullptr;
    }
}

// Check if a symbol can be used as an lvalue (assignable)
bool SymbolTable::canBeAssigned(const Symbol* symbol) {
    if (!symbol) return false;
    
    // Only variables and formal args can be assigned to, not functions
    return (symbol->type == SymbolType::GLOBAL_VAR || 
            symbol->type == SymbolType::LOCAL_VAR || 
            symbol->type == SymbolType::FORMAL_ARG);
}

// Get current scope level
int SymbolTable::getCurrentScopeLevel() const {
    return static_cast<int>(scopeStack.size()) - 1;
}

// Check if current scope is a function scope
bool SymbolTable::isCurrentScopeFunctionScope() const {
    return !isFunctionScope.empty() && isFunctionScope.back();
}

// Print symbol table for debugging
void SymbolTable::print() const {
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