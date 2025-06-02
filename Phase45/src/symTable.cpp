#include "symTable.h"
#include <iostream>
#include <algorithm>
int blockId = 0;
bool close = false;
unsigned programVarOffset = 0;
unsigned functionLocalOffset = 0;
unsigned formalArgOffset = 0;
unsigned scopeSpaceCounter = 1;

// Symbol constructor implementation
Symbol::Symbol()
    : name(""), type(SymbolType::GLOBAL_VAR), line(0), scopeLevel(0), 
      isActive(true), isArg(false), inFunc(false), blockNum(blockId), 
      space(programvar), offset(0), aux_quad_val(0), totalLocals(0),
      returnExitList(nullptr) {}

Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), 
      isArg(false), inFunc(false), blockNum(blockId), 
      space(programvar), offset(0), aux_quad_val(0), totalLocals(0),
      returnExitList(nullptr) {}
    
Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), 
      isArg(arg), inFunc(false), blockNum(blockId), 
      space(programvar), offset(0), aux_quad_val(0), totalLocals(0),
      returnExitList(nullptr) {}

Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), 
      isArg(arg), inFunc(inFunc), blockNum(blockId), 
      space(programvar), offset(0), aux_quad_val(0), totalLocals(0),
      returnExitList(nullptr) {}

Symbol::Symbol(std::string n, SymbolType t, unsigned int ln, int sl, bool arg, bool inFunc, int blockNum)
    : name(n), type(t), line(ln), scopeLevel(sl), isActive(true), 
      isArg(arg), inFunc(inFunc), blockNum(blockNum), 
      space(programvar), offset(0), aux_quad_val(0), totalLocals(0),
      returnExitList(nullptr) {}
// SymbolTable constructor
SymbolTable::SymbolTable(ContextTracker& ct) 
    : currentLine(1), activeScope(0), inArgumentEvaluation(false), contextTracker(ct) {
    scopeStack.push_back({});  // Start with a global scope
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
    if (close){
        blockId++;
    }
    contextTracker.blockStack.push(blockId);
    close = false;
    if (isFunction) { // if we're entering a function scope, we want to mark all symbols in the previous scope as inactive
        for (int i = 1; i < activeScope + 1; i++) {
            for (auto& pair : scopeStack[i]) {
                if ((pair.second.isActive || pair.second.isArg) && (pair.second.type == SymbolType::FORMAL_ARG || pair.second.type == SymbolType::LOCAL_VAR)) {
                    pair.second.isActive = false;
                    pair.second.isArg = false; 
                }
            }
        }
    }
    activeScope++;
}

// Exit the current scope (DON'T pop the last symbol map)
// Exit the current scope (DON'T pop the last symbol map)
// Exit the current scope (DON'T pop the last symbol map)
void SymbolTable::exitScope(bool isFunction) {
    if (activeScope > 0) {
        // Mark all symbols in the current scope as inactive
        if (activeScope < static_cast<int>(scopeStack.size())) {
            for (auto& pair : scopeStack[activeScope]) {
                pair.second.isActive = false;
            }
        }
        
        // Decrement the active scope counter
        activeScope--;
        if (contextTracker.blockStack.size() > 0) {
            contextTracker.blockStack.pop();
            if (contextTracker.blockStack.size() == 0) close = true;
        }
        
        // If exiting a function, reactivate variables in appropriate outer scopes
        if (isFunction) {
            // Check if we're still inside another function
            bool stillInFunction = contextTracker.isInFunction();
            
            // Get the current function we're in after exiting this one
            Symbol* currentFunc = stillInFunction ? contextTracker.getCurrentFunctionSymbol() : nullptr;
            
            // Loop through relevant outer scopes
            for (int i = 1; i <= activeScope; i++) {
                if (i < static_cast<int>(scopeStack.size())) {
                    for (auto& pair : scopeStack[i]) {
                        // Reactivate local variables
                        if (pair.second.type == SymbolType::LOCAL_VAR) {
                            // If we're no longer in any function, reactivate all outer scope variables
                            if (!stillInFunction) {
                                pair.second.isActive = true;
                            }
                            // If still in a function, only reactivate if not marked as inFunc
                            else if (!pair.second.inFunc) {
                                pair.second.isActive = true;
                            }
                        }
                        // Handle formal arguments more carefully
                        else if (pair.second.type == SymbolType::FORMAL_ARG) {
                            // Only reactivate if we're still in a function and this is that function's parameter
                            if (currentFunc && i == currentFunc->scopeLevel + 1) {
                                pair.second.isActive = true;
                            }
                        }
                    }
                }
            }
        }
    }
}
bool SymbolTable::isLibraryFunction(const std::string& name) const {
    return libFunctions.find(name) != libFunctions.end();
}

// Insert a global variable
bool SymbolTable::insertGlobalVar(const std::string& name) {
    if (scopeStack.empty()) {
        return false;
    }
    
    // Create the new global variable
    Symbol sym(name, SymbolType::GLOBAL_VAR, currentLine, 0);
    sym.space = programvar;
    sym.offset = currscopeoffset();
    incurrscopeoffset();
    
    scopeStack[0].insert({name, sym});
    return true;
}

bool SymbolTable::insertLocalVar(const std::string& name) {
    if (activeScope == 0) {
        Symbol sym(name, SymbolType::GLOBAL_VAR, currentLine, 0);
        sym.space = programvar;
        sym.offset = currscopeoffset();
        incurrscopeoffset();
        scopeStack[0].insert({name, sym});
    } else if (activeScope < static_cast<int>(scopeStack.size())) {
        Symbol sym(name, SymbolType::LOCAL_VAR, currentLine, activeScope, false, 
                   contextTracker.isInFunction(), blockId);
        sym.space = currscopespace();
        sym.offset = currscopeoffset();
        incurrscopeoffset();
        scopeStack[activeScope].insert({name, sym});
    } else {
        return false;
    }
    return true;
}

bool SymbolTable::insertFormalArg(const std::string& name) {
    if (activeScope <= 0) {
        return false;
    }
    
    Symbol sym(name, SymbolType::FORMAL_ARG, currentLine, activeScope, true);
    sym.space = currscopespace();  // Should be formalarg
    sym.offset = currscopeoffset();
    incurrscopeoffset();
    
    auto& currentScope = scopeStack[activeScope];
    currentScope.insert({name, sym});
    
    return true;
}

bool SymbolTable::insertFunction(const std::string& name) {
    if (activeScope < static_cast<int>(scopeStack.size())) {
        Symbol sym(name, SymbolType::USER_FUNC, currentLine, activeScope);
        sym.space = programvar;  // Functions are in global space
        sym.offset = 0;  // Functions don't need offsets
        sym.totalLocals = 0;  // Will be set later
        scopeStack[activeScope].insert({name, sym});
        return true;
    }
    return false;
}

void SymbolTable::setArgumentFlag(bool value) {
    if (activeScope < static_cast<int>(scopeStack.size())) {
        for (auto& pair : scopeStack[activeScope]) {
            pair.second.isArg = value;
        }
    }
}

// Check if a variable can be accessed from the current scope
bool SymbolTable::isAccessible(const Symbol* symbol) {

    if (!symbol )
        return false;
    if (!symbol->isActive) {
            return false;
    }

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
        // if the symobl is an argument and / or the symbol is active, we can access it
        if (symbol->scopeLevel < activeScope && ((inArgumentEvaluation && symbol->isArg)|| symbol->isActive)) {
            return true;
        }
    
        return false;
    }
    return true;
}

// Lookup a symbol by name in the symbol table
Symbol* SymbolTable::lookup(const std::string& name, bool forceGlobal, bool localOnly) {
    try {
        if (scopeStack.empty()) {
            return nullptr;
        }
        
        // For global scope lookup
        if (forceGlobal) {
            auto& globalScope = scopeStack.front();
            auto it = globalScope.find(name);
            if (it != globalScope.end()) {
                return &(it->second);
            }
            return nullptr;
        }
        
        // For local only lookup
        if (localOnly) {
           if (activeScope >= static_cast<int>(scopeStack.size())) { return nullptr; }
            auto& currentScopeMap = scopeStack[activeScope];
            
            auto range = currentScopeMap.equal_range(name); // Get all entries for 'name'
            for (auto it = range.first; it != range.second; ++it) {
                if (isAccessible(&(it->second))) { // Check each one
                    return &(it->second); // Return the first accessible one
                }
            }
            return nullptr; // None found or none accessible
        }
        
        // Normal lookup
        if (activeScope < static_cast<int>(scopeStack.size())) {
            auto& currentScope = scopeStack[activeScope];
            
            // Use reverse iterators to start from the end of the multimap
            for (auto rit = currentScope.rbegin(); rit != currentScope.rend(); ++rit) {
                if (rit->first == name && isAccessible(&(rit->second))) {
                    return &(rit->second);
                }
            }
        }
        
        // Check enclosing scopes
        for (int i = activeScope - 1; i >= 0; i--) {
            if (i >= static_cast<int>(scopeStack.size())) {
                continue;
            }
            auto& scope = scopeStack[i];
            auto it = scope.find(name);
            if (it != scope.end()) {
                Symbol* sym = &(it->second);
                if (isAccessible(sym)){
                    return sym;
                }else 
                    return nullptr; // Not accessible    
            }
        }
        
        return nullptr;
    } catch (...) {
        std::cerr << "UNKNOWN EXCEPTION in lookup" << std::endl;
        return nullptr;
    }
}


Symbol* SymbolTable::lookupAll(const std::string& name) {
    for (int i = activeScope; i >= 0; i--) {
        if (i < static_cast<int>(scopeStack.size())) {
            auto& scope = scopeStack[i];
            auto it = scope.find(name);
        
            if (it != scope.end() && activeScope != it->second.scopeLevel && contextTracker.isInFunction()  && !it->second.inFunc &&
                !it->second.isArg && it->second.blockNum == contextTracker.blockStack.top()) {
                return &(it->second);
            }
        }
    }
    return nullptr;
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


scopespace_t currscopespace(void) {
    if (scopeSpaceCounter == 1)
        return programvar;
    else if (scopeSpaceCounter % 2 == 0)
        return formalarg;
    else 
        return functionlocal;
}

unsigned currscopeoffset(void) {
    if (currscopespace() == programvar)
        return programVarOffset;
    else if (currscopespace() == functionlocal)
        return functionLocalOffset;
    else
        return formalArgOffset;
}

void incurrscopeoffset(void) {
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

void enterscopespace(void) {
    ++scopeSpaceCounter;
}

void exitscopespace(void) {
    if (scopeSpaceCounter > 1) {
        --scopeSpaceCounter;
    }
}

void resetformalargoffset(void) {
    formalArgOffset = 0;
}

void resetfunctionlocaloffset(void) {
    functionLocalOffset = 0;
}

void resetcurrscopeoffset(unsigned n) {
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