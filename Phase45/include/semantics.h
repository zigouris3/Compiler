#ifndef SEMANTICS_H
#define SEMANTICS_H

#include "symtable.h"
#include <string>

// Helper function for handling "local identifier" lvalue
Symbol* handleLocalIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber);

// Helper function for handling "plain identifier" lvalue
Symbol* handlePlainIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber);

// Helper function for handling "global identifier" lvalue (::id)
Symbol* handleGlobalIdentifier(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber);

// Helper function for handling function definitions
Symbol* handleFunctionDefinition(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber);

// Helper function for handling function formal parameters
Symbol* handleFormalParameter(SymbolTable& symbolTable, const std::string& name, unsigned int lineNumber);

// Helper function for checking assignability
bool checkAssignable(SymbolTable& symbolTable, Symbol* symbol, unsigned int lineNumber);

// Helper function for checking function callability
bool checkCallable(SymbolTable& symbolTable, Symbol* symbol, unsigned int lineNumber);

#endif // SEMANTICS_H