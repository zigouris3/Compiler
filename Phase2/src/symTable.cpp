#include "symTable.h"
#include <iostream>
#include <algorithm>

// Symbol constructor implementation
Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true) {}
// Add a default constructor (this is needed for std::unordered_map)
Symbol::Symbol()
    : name(""), type(SymbolType::GLOBAL_VAR), line(0), scopeLevel(0), isActive(true) {}

// SymbolTable constructor
SymbolTable::SymbolTable() : currentLine(1), activeScope(0) {
    scopeStack.push_back({});  // Start with a global scope
    isFunctionScope.push_back(false);  // Global scope is not a function scope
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
    activeScope++;
}

// Exit the current scope (DON'T pop the last symbol map)
void SymbolTable::exitScope() {
    if (activeScope > 0) {
        // Mark all symbols in the current scope as inactive
        if (activeScope < static_cast<int>(scopeStack.size())) {
            for (auto& pair : scopeStack[activeScope]) {
                pair.second.isActive = false;
            }
        }
        
        // Just decrement the active scope counter
        activeScope--;
    }
}

bool SymbolTable::isLibraryFunction(const std::string& name) const {
    return libFunctions.find(name) != libFunctions.end();
}

// Insert a global variable
bool SymbolTable::insertGlobalVar(const std::string& name) {
    // Only insert in global scope (scope 0)
    if (scopeStack.empty()) {
        return false;
    }
    
    // Create the new global variable
    scopeStack[0].emplace(name, Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0));
    return true;
}

// Insert a local variable
bool SymbolTable::insertLocalVar(const std::string& name) {
    // If we're in global scope, it's a global variable
    if (activeScope == 0) {
        scopeStack[0].emplace(name, Symbol(name, SymbolType::GLOBAL_VAR, currentLine, 0));
    } else if (activeScope < static_cast<int>(scopeStack.size())) {
        scopeStack[activeScope].emplace(name, Symbol(name, SymbolType::LOCAL_VAR, currentLine, activeScope));
    } else {
        return false; // Invalid scope
    }
    
    return true;
}

// Insert a function formal argument
bool SymbolTable::insertFormalArg(const std::string& name) {
    // Must be in a function scope
    if (activeScope <= 0 || activeScope >= static_cast<int>(isFunctionScope.size()) || !isFunctionScope[activeScope]) {
        return false;
    }
    
    // Create the new formal argument
    scopeStack[activeScope].emplace(name, Symbol(name, SymbolType::FORMAL_ARG, currentLine, activeScope));
    return true;
}

// Insert a user-defined function
bool SymbolTable::insertFunction(const std::string& name) {
    // Create the new function in the current scope
    if (activeScope < static_cast<int>(scopeStack.size())) {
        scopeStack[activeScope].emplace(name, Symbol(name, SymbolType::USER_FUNC, currentLine, activeScope));
        return true;
    }
    return false;
}

// Check if a symbol exists in the current scope
bool SymbolTable::existsInCurrentScope(const std::string& name) {
    if (activeScope >= static_cast<int>(scopeStack.size())) {
        return false;
    }
    auto& currentScope = scopeStack[activeScope];
    return currentScope.find(name) != currentScope.end();
}

// Get symbol type in current scope (if it exists)
SymbolType SymbolTable::getSymbolTypeInCurrentScope(const std::string& name) {
    if (activeScope >= static_cast<int>(scopeStack.size())) {
        return SymbolType::GLOBAL_VAR; // Default
    }
    auto& currentScope = scopeStack[activeScope];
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
    if (symbol->scopeLevel == activeScope) {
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
        for (int i = symbol->scopeLevel + 1; i <= activeScope && i < static_cast<int>(isFunctionScope.size()); i++) {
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
        if (scopeStack.empty()) {
            return nullptr;
        }
        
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
        
        // 2. If localOnly, only check the current active scope
        if (localOnly) {
            if (activeScope >= static_cast<int>(scopeStack.size())) {
                return nullptr;
            }
            auto& currentScope = scopeStack[activeScope];
            auto it = currentScope.find(name);
            if (it != currentScope.end()) {
                return &(it->second);  // Found in current scope
            }
            return nullptr;  // Not found in current scope
        }
        
        // 3. Normal lookup: check current scope first
        if (activeScope < static_cast<int>(scopeStack.size())) {
            auto& currentScope = scopeStack[activeScope];
            auto it = currentScope.find(name);
            if (it != currentScope.end()) {
                return &(it->second);  // Found in the current scope
            }
        }
        
        // 4. Check in enclosing scopes up to global
        for (int i = activeScope - 1; i >= 0; i--) {
            if (i >= static_cast<int>(scopeStack.size())) continue;
            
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
    return activeScope;
}

// Check if current scope is a function scope
bool SymbolTable::isCurrentScopeFunctionScope() const {
    return activeScope < static_cast<int>(isFunctionScope.size()) && 
           activeScope >= 0 && isFunctionScope[activeScope];
}

// Print symbol table for debugging
void SymbolTable::print() const {
    // Print each scope separately
    for (size_t scope = 0; scope < scopeStack.size(); scope++) {
        // Skip empty scopes
        if (scopeStack[scope].empty()) {
            continue;
        }
        
        // Print scope header
        if (scope == 0) {
            std::cout << "-----------     Scope #0     -----------" << std::endl;
        } else {
            std::cout << "\n-----------     Scope #" << scope << "     -----------" << std::endl;
        }
        
        // Collect symbols for this scope
        std::vector<std::pair<std::string, Symbol>> scopeSymbols;
        for (const auto& entry : scopeStack[scope]) {
            scopeSymbols.push_back(entry);
        }
        
        // Define a comparison function for sorting - C++11 compatible
        struct SymbolCompare {
            static int getTypeOrder(SymbolType type) {
                switch (type) {
                    case SymbolType::LIB_FUNC:   return 1;
                    case SymbolType::USER_FUNC:  return 2;
                    case SymbolType::FORMAL_ARG: return 3;
                    case SymbolType::GLOBAL_VAR: return 4;
                    case SymbolType::LOCAL_VAR:  return 5;
                    default:                     return 6;
                }
            }
            
            bool operator()(const std::pair<std::string, Symbol>& a, 
                            const std::pair<std::string, Symbol>& b) const {
                int orderA = getTypeOrder(a.second.type);
                int orderB = getTypeOrder(b.second.type);
                
                if (orderA != orderB) {
                    return orderA < orderB;
                }
                
                return a.first < b.first;
            }
        };
        
        // Sort symbols
        std::sort(scopeSymbols.begin(), scopeSymbols.end(), SymbolCompare());
        
        // Print each symbol
        for (const auto& entry : scopeSymbols) {
            const std::string& name = entry.first;
            const Symbol& sym = entry.second;
            
            std::string typeStr;
            switch (sym.type) {
                case SymbolType::LIB_FUNC:
                    typeStr = "[library function]";
                    break;
                case SymbolType::USER_FUNC:
                    typeStr = "[user function]";
                    break;
                case SymbolType::FORMAL_ARG:
                    typeStr = "[formal argument]";
                    break;
                case SymbolType::GLOBAL_VAR:
                    typeStr = "[global variable]";
                    break;
                case SymbolType::LOCAL_VAR:
                    typeStr = "[local variable]";
                    break;
            }
            
            std::cout << "\"" << name << "\" " << typeStr << " (line " 
                      << sym.line << ") (scope " << sym.scopeLevel << ")" << std::endl;
        }
    }
}