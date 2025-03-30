#include "semantics.h"
#include <iostream>

// Helper function for handling "local identifier" lvalue
Symbol* handleLocalIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber) {
    symbolTable.setCurrentLine(lineNumber);
    
    // First check if this identifier exists in current scope
    Symbol* symbol = symbolTable.lookup(name, false, true);  // localOnly=true
    
    if (symbol) {
        // Symbol exists in current scope, use it
        return symbol;
    } else {
        // Symbol doesn't exist in current scope
        
        // Check if we're in global scope (scope 0)
        if (symbolTable.getCurrentScopeLevel() == 0) {
            // In global scope, 'local' keyword is ignored and creates a global variable
            
            // First check if it collides with a library function
            if (symbolTable.isLibraryFunction(name)) {
                std::cerr << "Error at line " << lineNumber 
                          << ": Cannot shadow library function '" << name << "'" << std::endl;
                return nullptr;
            }
            
            // Insert new global variable
            bool success = symbolTable.insertGlobalVar(name);
            if (!success) {
                std::cerr << "Error at line " << lineNumber 
                          << ": Variable insertion failed for '" << name << "'" << std::endl;
                return nullptr;
            }
        } else {
            // In a local scope, create a new local variable
            
            // First check if it collides with a library function
            if (symbolTable.isLibraryFunction(name)) {
                std::cerr << "Error at line " << lineNumber 
                          << ": Cannot shadow library function '" << name << "'" << std::endl;
                return nullptr;
            }
            
            // Insert new local variable
            bool success = symbolTable.insertLocalVar(name);
            if (!success) {
                std::cerr << "Error at line " << lineNumber 
                          << ": Variable insertion failed for '" << name << "'" << std::endl;
                return nullptr;
            }
        }
        
        // Get the newly created symbol
        return symbolTable.lookup(name);
    }
}

// Helper function for handling "plain identifier" lvalue
Symbol* handlePlainIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber) {
    symbolTable.setCurrentLine(lineNumber);
    
    // First try to find the identifier in accessible scopes
    Symbol* symbol = symbolTable.lookup(name);
    
    if (symbol) {
        // Symbol found and is accessible
        return symbol;
    } 
    
    // Symbol not found in accessible scopes
    // Check if it exists but isn't accessible
    Symbol* existingSymbol = symbolTable.lookupAll(name);
    
    if (existingSymbol) {
        // Symbol exists but isn't accessible
        // Error already reported by isAccessible in the lookup method
        return nullptr;
    }
    
    // Symbol truly doesn't exist, create a new one
    // First check if it collides with a library function
    if (symbolTable.isLibraryFunction(name)) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Cannot shadow library function '" << name << "'" << std::endl;
        return nullptr;
    }
    
    // Insert as appropriate based on current scope
    bool success;
    if (symbolTable.getCurrentScopeLevel() == 0) {
        success = symbolTable.insertGlobalVar(name);
    } else {
        success = symbolTable.insertLocalVar(name);
    }
    
    if (!success) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Variable insertion failed for '" << name << "'" << std::endl;
        return nullptr;
    }
    
    // Get the newly created symbol
    return symbolTable.lookup(name);
}

// Helper function for handling "global identifier" lvalue (::id)
Symbol* handleGlobalIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber) {
    symbolTable.setCurrentLine(lineNumber);
    
    // Look only in global scope
    Symbol* symbol = symbolTable.lookup(name, true);  // forceGlobal=true
    
    if (symbol) {
        // Global symbol found
        return symbol;
    } else {
        // Global symbol not found - this is an error for ::id
        std::cerr << "Error at line " << lineNumber 
                  << ": Global symbol '" << name << "' not found" << std::endl;
        return nullptr;
    }
}

// Helper function for handling function definitions
Symbol* handleFunctionDefinition(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber) {
    symbolTable.setCurrentLine(lineNumber);
    
    // Check if name already exists in current scope
    Symbol* existingSymbol = symbolTable.lookup(name, false, true);  // localOnly=true
    
    if (existingSymbol) {
        // Symbol already exists in current scope
        if (existingSymbol->type == SymbolType::GLOBAL_VAR || 
            existingSymbol->type == SymbolType::LOCAL_VAR ||
            existingSymbol->type == SymbolType::FORMAL_ARG) {
            std::cerr << "Error at line " << lineNumber 
                      << ": Cannot redefine variable '" << name << "' as function" << std::endl;
            return nullptr;
        } else if (existingSymbol->type == SymbolType::USER_FUNC) {
            std::cerr << "Error at line " << lineNumber 
                      << ": Function '" << name << "' already defined" << std::endl;
            return nullptr;
        }
    }
    
    // Check for library function collision
    if (symbolTable.isLibraryFunction(name)) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Cannot shadow library function '" << name << "'" << std::endl;
        return nullptr;
    }
    
    // Insert function in current scope
    bool success = symbolTable.insertFunction(name);
    if (!success) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Function insertion failed for '" << name << "'" << std::endl;
        return nullptr;
    }
    
    // Enter function scope (for formal parameters and body)
    symbolTable.enterScope(true);
    
    return symbolTable.lookup(name, false, false);  // Look in all accessible scopes
}

// Helper function for handling function formal parameters
// Helper function for handling function formal parameters
Symbol* handleFormalParameter(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber) {
    symbolTable.setCurrentLine(lineNumber);
    // Check if name already exists in current scope (the function's scope)
    // std::cout << "DEBUG: handleFormalParameter: name: " << name << std::endl;
    Symbol* existingSymbol = symbolTable.lookup(name, false, true);  // localOnly=true
    
    if (existingSymbol) {
        // std::cout << "DEBUG: handleFormalParameter: existingSymbol: " << (existingSymbol ? existingSymbol->name : "nullptr") << std::endl;
        // std::cout << "isActive: " << existingSymbol->isActive << std::endl;
        // std::cout << "isArg: " << existingSymbol->isArg << std::endl;
        // std::cout << "scopeLevel: " << existingSymbol->scopeLevel << std::endl;
        // Only report error if the found symbol is also a formal parameter in this scope
        // This allows reusing parameter names in different functions
        if (existingSymbol->type == SymbolType::FORMAL_ARG && 
            existingSymbol->scopeLevel == symbolTable.getCurrentScopeLevel()) {
            std::cerr << "Error at line " << lineNumber 
                      << ": Formal parameter '" << name << "' already declared" << std::endl;
            return nullptr;
        }
    }
    
    // Check for library function collision
    if (symbolTable.isLibraryFunction(name)) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Cannot shadow library function '" << name << "'" << std::endl;
        return nullptr;
    }
    
    // Insert formal parameter
    bool success = symbolTable.insertFormalArg(name);
    if (!success) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Formal parameter insertion failed for '" << name << "'" << std::endl;
        return nullptr;
    }
    // std:: cout << "DEBUG: handleFormalParameter: inserted formal parameter '" << name << "'" << std::endl;
    // std::cout << "debug: info for symbol: " << symbolTable.lookup(name)->name << std::endl;
    return symbolTable.lookup(name, false, false);  // Look in current scope only
}

bool checkAssignable(SymbolTable& symbolTable, Symbol* symbol, unsigned int lineNumber) {
    // If symbol is nullptr, it means it's a member access or function call result
    // At this stage of the compiler, we'll allow assigning to these
    if (!symbol) {
        return true;
    }
    
    if (!symbolTable.canBeAssigned(symbol)) {
        std::cerr << "Error at line " << lineNumber 
                  << ": Cannot assign to '" << symbol->name << "' (it's a function)" << std::endl;
        return false;
    }
    
    return true;
}

// Helper function for checking function callability
// Helper function for checking function callability
bool checkCallable(SymbolTable& symbolTable, Symbol* symbol, unsigned int lineNumber) {
    
    // If symbol is nullptr, it means it's a member access or method call
    if (!symbol) {
        return true;
    }
    
    // In Alpha language, global variables and user-defined functions can be called
    if (symbol->type == SymbolType::GLOBAL_VAR || 
        symbol->type == SymbolType::USER_FUNC || 
        symbol->type == SymbolType::LIB_FUNC) {
        return true;
    }
    
    // Other types (local variables, formal args) cannot be called
    std::cerr << "Error at line " << lineNumber 
              << ": '" << symbol->name << "' is not a function" << std::endl;
    return false;
}