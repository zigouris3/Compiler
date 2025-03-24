#include <cstring>
#include <cstdlib>
#include <iostream>
#include "parser.tab.h"
#include "../include/al.h"          // Your lexer header

extern int yylineno;
extern char* yytext;
extern alpha_token_t* head;

// Current token being processed
alpha_token_t* current_token = NULL;

// Helper function to convert token strings to integers
int convertToInt(const char* str) {
    return atoi(str);
}

// Helper function to convert token strings to floats
double convertToFloat(const char* str) {
    return atof(str);
}

// This is the function Bison expects
int yylex() {
    // If there's a current token, process it first
    if (current_token != NULL) {
        alpha_token_t* temp = current_token;
        current_token = NULL;
        
        // Save token line number
        yylineno = temp->line;
        
        // Process token based on type
        if (strcmp(temp->type, "ID") == 0) {
            yylval.str = strdup(temp->value);
            return IDENTIFIER;
        }
        else if (strcmp(temp->type, "STRING") == 0) {
            yylval.str = strdup(temp->value);
            return STRING;
        }
        else if (strcmp(temp->type, "INT") == 0) {
            yylval.intval = convertToInt(temp->value);
            return INTEGER;
        }
        else if (strcmp(temp->type, "FLOAT") == 0) {
            yylval.floatval = convertToFloat(temp->value);
            return FLOAT;
        }
        else if (strcmp(temp->type, "KEYWORD") == 0) {
            // Map keywords to token IDs
            if (strcmp(temp->value, "IF") == 0) return IF;
            if (strcmp(temp->value, "ELSE") == 0) return ELSE;
            if (strcmp(temp->value, "WHILE") == 0) return WHILE;
            if (strcmp(temp->value, "FOR") == 0) return FOR;
            if (strcmp(temp->value, "FUNCTION") == 0) return FUNCTION;
            if (strcmp(temp->value, "RETURN") == 0) return RETURN;
            if (strcmp(temp->value, "BREAK") == 0) return BREAK;
            if (strcmp(temp->value, "CONTINUE") == 0) return CONTINUE;
            if (strcmp(temp->value, "AND") == 0) return AND;
            if (strcmp(temp->value, "NOT") == 0) return NOT;
            if (strcmp(temp->value, "OR") == 0) return OR;
            if (strcmp(temp->value, "LOCAL") == 0) return LOCAL;
            if (strcmp(temp->value, "TRUE") == 0) return TRUE;
            if (strcmp(temp->value, "FALSE") == 0) return FALSE;
            if (strcmp(temp->value, "NIL") == 0) return NIL;
        }
        else if (strcmp(temp->type, "OPERATOR") == 0) {
            // Map operators to token IDs
            if (strcmp(temp->value, "ASSIGN") == 0) return ASSIGN;
            if (strcmp(temp->value, "PLUS") == 0) return PLUS;
            if (strcmp(temp->value, "MINUS") == 0) return MINUS;
            if (strcmp(temp->value, "MULTI") == 0) return MULTI;
            if (strcmp(temp->value, "DIV") == 0) return DIV;
            if (strcmp(temp->value, "MOD") == 0) return MOD;
            if (strcmp(temp->value, "EQUAL") == 0) return EQUAL;
            if (strcmp(temp->value, "NEQUAL") == 0) return NEQUAL;
            if (strcmp(temp->value, "INC") == 0) return INC;
            if (strcmp(temp->value, "DEC") == 0) return DEC;
            if (strcmp(temp->value, "GT") == 0) return GT;
            if (strcmp(temp->value, "LT") == 0) return LT;
            if (strcmp(temp->value, "GTE") == 0) return GTE;
            if (strcmp(temp->value, "LTE") == 0) return LTE;
        }
        else if (strcmp(temp->type, "PUNCTUATION") == 0) {
            // Map punctuation to token IDs
            if (strcmp(temp->value, "LEFT_BRACE") == 0) return LAB;
            if (strcmp(temp->value, "RIGHT_BRACE") == 0) return RAB;
            if (strcmp(temp->value, "LEFT_BRACKET") == 0) return LB;
            if (strcmp(temp->value, "RIGHT_BRACKET") == 0) return RB;
            if (strcmp(temp->value, "LEFT_PAREN") == 0) return LP;
            if (strcmp(temp->value, "RIGHT_PAREN") == 0) return RP;
            if (strcmp(temp->value, "SEMICOLON") == 0) return SEMI;
            if (strcmp(temp->value, "COMMA") == 0) return COMMA;
            if (strcmp(temp->value, "COLON") == 0) return COLON;
            if (strcmp(temp->value, "NS") == 0) return NS;
            if (strcmp(temp->value, "DOT") == 0) return DOT;
            if (strcmp(temp->value, "DOUBLE_DOT") == 0) return DD;
        }
        // Skip comments
        else if (strcmp(temp->type, "COMMENT") == 0 || 
                 strcmp(temp->type, "BLOCK_COMMENT") == 0 || 
                 strcmp(temp->type, "SINGLE_LINE_COMMENT") == 0 || 
                 strcmp(temp->type, "NESTED_COMMENT") == 0) {
            // Recursively get the next token
            return yylex();
        }
        
        // Return 0 for unknown token types, signaling an error
        std::cerr << "Unknown token type: " << temp->type << " with value: " << temp->value << std::endl;
        return 0;
    }
    
    // If we don't have a current token, get the next token from alpha_yylex
    alpha_token_t* token = head;
    if (token == NULL) {
        void* dummy = NULL;
        int result = alpha_yylex(dummy);
        if (result == 0) {
            // If no tokens, return 0 (end of file)
            return 0;
        }
        token = head;
    }
    
    // Update head to point to the next token
    head = token->next;
    
    // Process the token
    current_token = token;
    return yylex();  // Recursively process the token
}