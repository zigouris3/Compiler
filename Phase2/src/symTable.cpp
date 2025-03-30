#include "symTable.h"
#include <iostream>
#include <algorithm>

// Symbol constructor implementation
Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), isArg(false) {}
    
Symbol::Symbol()
    : name(""), type(SymbolType::GLOBAL_VAR), line(0), scopeLevel(0), isActive(true), isArg(false) {}

    Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), isArg(arg){}
    
// SymbolTable constructor
SymbolTable::SymbolTable() : currentLine(1), activeScope(0), inArgumentEvaluation(false) {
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
    if (activeScope + 1 >= static_cast<int>(scopeStack.size())) {
        scopeStack.push_back({});
    }
    
    if (isFunction) {
        isFunctionScope.push_back(true);
        // std::cout << "DEBUG: Entering function scope "<< activeScope << std::endl;
        // make all the symbols in the previous scopes inactive but not global
        for (int i = 1; i < activeScope + 1; i++) {
            for (auto& pair : scopeStack[i]) {
                // std:: cout << "DEBUG: Checking symbol '" << pair.second.name << "' in scope " << i << std::endl;
                if ((pair.second.isActive || pair.second.isArg) && (pair.second.type == SymbolType::FORMAL_ARG || pair.second.type == SymbolType::LOCAL_VAR)) {
                    // std::cout << "DEBUG: Hiding symbol '" << pair.second.name << "' in scope " << i << std::endl;
                    // std::cout << "DEBUG: scopelevel: " << pair.second.scopeLevel << std::endl;
                    // std::cout << "DEBUG: activeScope: " << activeScope << std::endl;
                    pair.second.isActive = false;
                    pair.second.isArg = false; // Reset isArg flag for non-active symbols
                    // std::cout << "DEBUG: Symbol '" << pair.second.name << "' is now inactive" << std::endl;
                    // std::cout << "isArg: " << pair.second.isArg << std::endl;
                    // std::cout << "isActive: " << pair.second.isActive << std::endl;
                }
            }
        }
    } else {
        isFunctionScope.push_back(false);
    }
    activeScope++;
}

// Exit the current scope (DON'T pop the last symbol map)
void SymbolTable::exitScope(bool isFunction) {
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
    scopeStack[activeScope].emplace(name, Symbol(name, SymbolType::FORMAL_ARG, currentLine, activeScope, true));
    // std::cout << "DEBUG: Inserting formal argument '" << name << "' in scope " << activeScope << std::endl;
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

bool SymbolTable::existsInScope(const std::string& name, int scope) const {
    if (scope < 0 || scope >= static_cast<int>(scopeStack.size())) {
        return false;
    }
    
    auto it = scopeStack[scope].find(name);
    return it != scopeStack[scope].end();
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

void SymbolTable::setArgumentFlag(bool value) {
    // Apply the isArg flag to all symbols in current scope
    if (activeScope < static_cast<int>(scopeStack.size())) {
        for (auto& pair : scopeStack[activeScope]) {
            pair.second.isArg = value;
        }
    }
}

// Check if a variable can be accessed from the current scope
bool SymbolTable::isAccessible(const Symbol* symbol) {

        // std::cout << "DEBUG isAccessible: symbol->scopeLevel: " << symbol->scopeLevel
        //             << ", activeScope: " << activeScope << std::endl;
        // std::cout << "DEBUG isAccessible: symbol->isActive: " << symbol->isActive << std::endl;
        // std::cout << "DEBUG isAccessible: inArgumentEvaluation: " << inArgumentEvaluation << std::endl;
        // std::cout << "DEBUG isAccessible: symbol->isArg: " << symbol->isArg << std::endl;
        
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
    
    // IMPORTANT: If we're evaluating function arguments, allow access
    if (inArgumentEvaluation && symbol->isArg) {
        return true;
    }
    
    // For local variables and formal arguments, we need to check scope relationships
    if (symbol->type == SymbolType::LOCAL_VAR || 
        symbol->type == SymbolType::FORMAL_ARG) {
        
        // If the symbol is in global scope, it's always accessible
        if (symbol->scopeLevel == 0 && symbol->type == SymbolType::LOCAL_VAR) {
            return true;
        }
        
        // Variables from outer scopes are accessible
        // This is the key change - we're removing the function boundary check
        // and simply checking if the symbol is from an outer scope
        if (symbol->scopeLevel < activeScope && ((inArgumentEvaluation && symbol->isArg)|| symbol->isActive)) {
            // std::cout << "DEBUG isAccessible: Symbol '" << symbol->name 
            //           << "' is accessible from outer scope" << std::endl;
            // std::cout << "DEBUG isAccessible: symbol->scopeLevel: " << symbol->scopeLevel 
            //           << ", activeScope: " << activeScope << std::endl;
            // std::cout << "DEBUG isAccessible: symbol->isActive: " << symbol->isActive << std::endl;
            // std::cout << "DEBUG isAccessible: inArgumentEvaluation: " << inArgumentEvaluation << std::endl;
            // std::cout << "DEBUG isAccessible: symbol->isArg: " << symbol->isArg << std::endl;
            return true;
        }
        //printt info about the symbol
        
        // Variables from inner scopes are not accessible
        std::cerr << "Error at line " << currentLine 
                  << ": Cannot access '" << symbol->name << "' inside function" << std::endl;
        return false;
    }
    
    return true;
}
// Lookup a symbol by name in the symbol table
Symbol* SymbolTable::lookup(const std::string& name, bool forceGlobal, bool localOnly) {
     // std::cerr << "DEBUG lookup: Looking for symbol '" << name << std ::endl;
    //           << "', forceGlobal: " << forceGlobal 
    //           << ", localOnly: " << localOnly 
    //           << ", activeScope: " << activeScope << std::endl;
    
    try {
        if (scopeStack.empty()) {
            // std::cerr << "DEBUG lookup: Scope stack is empty, returning nullptr" << std::endl;
            return nullptr;
        }
        
        // 1. If the lookup follows "::", force a global scope lookup
        if (forceGlobal) {
            // std::cerr << "DEBUG lookup: Forcing global scope lookup" << std::endl;
            // Check in the global scope (the first scope in the stack)
            auto& globalScope = scopeStack.front();
            auto it = globalScope.find(name);
            if (it != globalScope.end()) {
                // std::cerr << "DEBUG lookup: Found in global scope, returning symbol" << std::endl;
                return &(it->second);  // Found in global scope
            }
            // std::cerr << "DEBUG lookup: Not found in global scope, returning nullptr" << std::endl;
            return nullptr;  // Not found in global scope
        }
        
        // 2. If localOnly, only check the current active scope
        if (localOnly) {
            // std::cerr << "DEBUG lookup: Checking local scope only" << std::endl;
            if (activeScope >= static_cast<int>(scopeStack.size())) {
                // std::cerr << "DEBUG lookup: Active scope out of range, returning nullptr" << std::endl;
                return nullptr;
            }
            auto& currentScope = scopeStack[activeScope];
            auto it = currentScope.find(name);
            if (it != currentScope.end() ) {
                // std:: cerr << "DEBUG lookup: Found in current scope, checking accessibility" << std::endl;
                Symbol* sym = &(it->second);
                // Use isAccessible to check if the symbol is active and accessible
                if (isAccessible(sym)) {
                    return sym;
                }
                // Found but not accessible
                return nullptr;
            }
            // std::cerr << "DEBUG lookup: Not found in current scope, returning nullptr" << std::endl;
            return nullptr;  // Not found in current scope
        }
        
        // 3. Normal lookup: check current scope first
        // std::cerr << "DEBUG lookup: Starting normal lookup, checking current scope first" << std::endl;
        if (activeScope < static_cast<int>(scopeStack.size())) {
            auto& currentScope = scopeStack[activeScope];
            auto it = currentScope.find(name);
            if (it != currentScope.end()) {
                // std::cerr << "DEBUG lookup: Found in current scope, returning symbol" << std::endl;
                return &(it->second);  // Found in the current scope
            }
        }
        
        // 4. Check in enclosing scopes up to global
        // std::cerr << "DEBUG lookup: Checking enclosing scopes" << std::endl;
        for (int i = activeScope - 1; i >= 0; i--) {
            if (i >= static_cast<int>(scopeStack.size())) {
                // std::cerr << "DEBUG lookup: Scope " << i << " out of range, skipping" << std::endl;
                continue;
            }
            
            // std::cerr << "DEBUG lookup: Checking scope " << i << std::endl;
            auto& scope = scopeStack[i];
            auto it = scope.find(name);
            if (it != scope.end()) {
                Symbol* sym = &(it->second);
                // std::cerr << "DEBUG lookup: Found symbol in scope " << i << ", checking accessibility" << std::endl;
                
                // Check if it's accessible based on function boundaries and symbol type
                bool accessible = isAccessible(sym);
                if (accessible) {
                    // std::cerr << "DEBUG lookup: Symbol is accessible, returning it" << std::endl;
                    return sym;  // Found in an accessible enclosing scope
                } else {
                    // std::cerr << "DEBUG lookup: Symbol is not accessible, returning nullptr" << std::endl;
                    // Found but not accessible due to function boundary
                    return nullptr;
                }
            }
        }
        
        // 5. Not found in any scope
        // std::cerr << "DEBUG lookup: Symbol not found in any scope, returning nullptr" << std::endl;
        return nullptr;
    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION in lookup: " << e.what() << std::endl;
        return nullptr;
    } catch (...) {
        std::cerr << "UNKNOWN EXCEPTION in lookup" << std::endl;
        return nullptr;
    }
}

Symbol* SymbolTable::lookupAll(const std::string& name) {
    // Check in all scopes from current down to global
    for (int i = activeScope; i >= 0; i--) {
        if (i < static_cast<int>(scopeStack.size())) {
            auto& scope = scopeStack[i];
            auto it = scope.find(name);
            if (it != scope.end()) {
                return &(it->second);  // Found in some scope
            }
        }
    }
    return nullptr;  // Not found in any scope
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
        
        // Define a comparison function for sorting - primary sort by line number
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
                // First sort by line number
                if (a.second.line != b.second.line) {
                    return a.second.line < b.second.line;
                }
                
                // If same line, sort by type
                int orderA = getTypeOrder(a.second.type);
                int orderB = getTypeOrder(b.second.type);
                
                if (orderA != orderB) {
                    return orderA < orderB;
                }
                
                // If same type, sort alphabetically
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