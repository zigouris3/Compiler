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
    
    public:
        SymbolTable() {
            enterScope();  // Start with a global scope
        }
    
        // Enter a new scope (push a new symbol map)
        void enterScope() {
            scopeStack.push_back({});
        }
    
        // Exit the current scope (pop the last symbol map)
        void exitScope() {
            if (!scopeStack.empty())
                scopeStack.pop_back();
        }
    
        // Insert a new symbol
        bool insert(const std::string& name, SymbolType type, const std::string& dataType) {
            if (scopeStack.back().find(name) != scopeStack.back().end()) {
                return false;  // Symbol already exists in the current scope
            }
            scopeStack.back()[name] = Symbol(name, type, dataType, scopeStack.size() - 1);
            return true;
        }
    
        // Lookup a symbol (search from inner scope to outer scope)
        Symbol* lookup(const std::string& name) {
            for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
                if (it->find(name) != it->end()) {
                    return &((*it)[name]);
                }
            }
            return nullptr;  // Not found
        }
    
        // Debug: Print symbol table
        void print() const {
            int level = 0;
            for (const auto& scope : scopeStack) {
                std::cout << "Scope Level " << level++ << ":\n";
                for (const auto& entry : scope) {
                    std::cout << "  " << entry.second.name << " (" << entry.second.dataType << ")\n";
                }
            }
        }
    };
    
#endif // SYMTABLE_H
    