#ifndef SYMTABLE_H
#define SYMTABLE_H

#include <iostream>    // For debugging, printing, etc.
#include <string>      // For std::string
#include <unordered_map> // For hash-based symbol table storage
#include <vector>      // For storing lists of symbols

enum class SymbolType { VARIABLE, FUNCTION, CONSTANT };  // Types of symbols

struct Symbol {
    std::string name;
    SymbolType type;
    std::string dataType;  // E.g., "int", "float", "bool"
    int scopeLevel;        // Helps with scope management
    
    Symbol(std::string n, SymbolType t, std::string dt, int sl)
        : name(n), type(t), dataType(dt), scopeLevel(sl) {}
};

class SymbolTable {
    private:
        std::vector<std::unordered_map<std::string, Symbol>> scopeStack;  // Stack of scopes
        std::vector<bool> isFunctionScope;  // Tracks which scopes are function scopes
        
    public:
        SymbolTable() {
            enterScope(false);  // Start with a global scope (not a function scope)
        }
        
        // Enter a new scope (push a new symbol map)
        void enterScope(bool isFunction = false) {
            scopeStack.push_back({});
            isFunctionScope.push_back(isFunction);
        }
        
        // Exit the current scope (pop the last symbol map)
        void exitScope() {
            if (!scopeStack.empty()) {
                scopeStack.pop_back();
                isFunctionScope.pop_back();
            }
        }
        
        // Insert a new symbol
        bool insert(const std::string& name, SymbolType type, const std::string& dataType) {
            if (scopeStack.back().find(name) != scopeStack.back().end()) {
                return false;  // Symbol already exists in the current scope
            }
            scopeStack.back()[name] = Symbol(name, type, dataType, scopeStack.size() - 1);
            return true;
        }
        
        // Check if a variable can be accessed from the current scope
        bool isAccessible(const Symbol* symbol) {
            if (!symbol) return false;
            
            // Global variables are always accessible
            if (symbol->scopeLevel == 0) return true;
            
            // Variables in current scope are accessible
            if (symbol->scopeLevel == scopeStack.size() - 1) return true;
            
            // Check if any function boundary exists between current scope and symbol's scope
            for (int i = symbol->scopeLevel + 1; i < scopeStack.size(); i++) {
                if (isFunctionScope[i]) {
                    return false;  // Function boundary exists - cannot access
                }
            }
            
            return true;  // No function boundaries - variable is accessible
        }
        
        // Lookup a symbol (search from inner scope to outer scope)
        Symbol* lookup(const std::string& name, bool forceGlobal = false) {
            // 1. If the lookup follows "::", force a global scope lookup
            if (forceGlobal) {
                // Check in the global scope (the first scope in the stack)
                auto& globalScope = scopeStack.front();
                if (globalScope.find(name) != globalScope.end()) {
                    return &globalScope[name];  // Found in global scope
                }
                return nullptr;  // Not found in global scope
            }
            
            // 2. Check in the current (most recent) scope
            auto& currentScope = scopeStack.back();
            if (currentScope.find(name) != currentScope.end()) {
                return &currentScope[name];  // Found in the current scope
            }
            
            // 3. Check in enclosing scopes
            for (int i = scopeStack.size() - 2; i >= 0; i--) {
                auto& scope = scopeStack[i];
                if (scope.find(name) != scope.end()) {
                    Symbol* sym = &scope[name];
                    // Check if it's accessible based on function boundaries
                    if (isAccessible(sym)) {
                        return sym;  // Found in an accessible enclosing scope
                    } else {
                        // Found but not accessible due to function boundary
                        return nullptr;
                    }
                }
            }
            
            // 4. If not found in any scope, return nullptr
            return nullptr;
        }
        
        // Get specifically a variable from any accessible scope
        Symbol* lookupVariable(const std::string& name, bool forceGlobal = false) {
            Symbol* sym = lookup(name, forceGlobal);
            if (sym && sym->type == SymbolType::VARIABLE) {
                return sym;
            }
            return nullptr;
        }
        
        // Get specifically a function from any accessible scope
        Symbol* lookupFunction(const std::string& name, bool forceGlobal = false) {
            Symbol* sym = lookup(name, forceGlobal);
            if (sym && sym->type == SymbolType::FUNCTION) {
                return sym;
            }
            return nullptr;
        }
        
        // Debug: Print symbol table
        void print() const {
            std::cout << "Symbol Table:\n";
            for (size_t i = 0; i < scopeStack.size(); i++) {
                std::cout << "Scope Level " << i << (isFunctionScope[i] ? " (function)" : "") << ":\n";
                for (const auto& entry : scopeStack[i]) {
                    const Symbol& sym = entry.second;
                    std::string typeStr;
                    switch (sym.type) {
                        case SymbolType::VARIABLE: typeStr = "Variable"; break;
                        case SymbolType::FUNCTION: typeStr = "Function"; break;
                        case SymbolType::CONSTANT: typeStr = "Constant"; break;
                    }
                    std::cout << "  " << sym.name << " (" << typeStr << ", " << sym.dataType << ")\n";
                }
            }
        }
};

#endif // SYMTABLE_H