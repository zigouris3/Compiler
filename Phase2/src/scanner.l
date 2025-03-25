%option noyywrap
%option yylineno
%{
// Declare any other necessary structures or functions here
/***
Authors:    Dimitris Zigouris csd4631
            Kiriaki Palasidi  csd3815
            Giorgos Arvanitis csd4592
***/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>  // Include std::string
#include <iostream>
#include "../include/al.h"
#include "parser.tab.hpp"
/* The struct of the tokens and their necessary functions */
struct alpha_token_t{
    unsigned int num; //the number of token
    unsigned int line; //line token was spotted
    char* value;
    char* rawV;
    char* type;
    struct alpha_token_t *next;
    struct alpha_token_t *prev;
};

char* strdup(const char* str) {
    size_t len = strlen(str) + 1;
    char* copy = (char*)malloc(len);
    if (copy) {
        memcpy(copy, str, len);
    }
    return copy;
}

/* First token and and the counter of the tokens */
alpha_token_t *head = NULL; 
int tokenCount = 0;

const char* keyword_str[] = {
    "IF", "ELSE", "WHILE", "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE",
    "AND", "NOT", "OR", "LOCAL", "TRUE", "FALSE", "NIL"
};
const char* operator_str[] = {
    "ASSIGN", "PLUS", "MINUS", "MULTI", "DIV", "MOD", "EQUAL", "NEQUAL",
    "INC", "DEC", "GT", "LT", "GTE", "LTE"
};
const char* punc_str[] = {
    "LEFT_BRACE", "RIGHT_BRACE", "LEFT_BRACKET", "RIGHT_BRACKET",
    "LEFT_PAREN", "RIGHT_PAREN", "SEMICOLON", "COMMA", "COLON", "NS",
    "DOT", "DOUBLE_DOT"
};

struct TokenMap{
    const char *str;
    int enum_val;
};

TokenMap keyword_map[] = {
    {"if", IF}, {"else", ELSE}, {"while", WHILE}, {"for", FOR},
    {"function", FUNCTION}, {"return", RETURN}, {"break", BREAK},
    {"continue", CONTINUE}, {"and", AND}, {"not", NOT}, {"or", OR},
    {"local", LOCAL}, {"true", TRUE}, {"false", FALSE}, {"nil", NIL},
    {NULL, -1}  // Sentinel value (end of array)
};

TokenMap operator_map[] = {
    {"=", ASSIGN}, {"+", PLUS}, {"-", MINUS}, {"*", MULTI}, {"/", DIV},
    {"%", MOD}, {"==", EQUAL}, {"!=", NEQUAL}, {"++", INC}, {"--", DEC},
    {">", GT}, {"<", LT}, {">=", GTE}, {"<=", LTE},
    {NULL, -1}  // Sentinel value
};

TokenMap punc_map[] = {
    {"{", LAB}, {"}", RAB}, {"[", LB}, {"]", RB}, {"(", LP}, {")", RP},
    {";", SEMI}, {",", COMMA}, {":", COLON}, {"::", NS}, {".", DOT}, {"..", DD},
    {NULL, -1}  // Sentinel value
};


%}

/*Regular expressions*/
letter [a-zA-Z]
digit [0-9]
underscore [_]
id {letter}({letter}|{digit}|{underscore})*
int {digit}+
float {int}+\.{int}*
keyword while|for|if|else|and|not|nil|or|true|false|local|function|continue|break|return
operator =|==|!=|>=|<=|<|>|\+|\+\+|--|-=|\+=|\/|\*|-|%|\*=|\/=
punc_mark \{|\}|\[|\]|\(|\)|;|,|:|::|\.|\.\.
delim [ \n\t\v\r]
string \"(\\.|[^\"])*\"  
comment \/\/.*

/*=====================================================================================================================================*/
%%

"/*"    { handleComment("BLOCK_COMMENT");}
"//".*    { /* Skip single-line comments */ }
{delim} {}
{int} {
    sscanf(yytext, "%d", &yylval.intval);
   newToken(++tokenCount, yylineno, yytext, yytext, "INT");
   return INTEGER;
    
}

{keyword} {
  int enum_val = find_enum(yytext, keyword_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized keyword %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  
  // Find the index in the keyword_map array
  int index = 0;
  while (keyword_map[index].str != NULL) {
      if (keyword_map[index].enum_val == enum_val) {
          break;
      }
      index++;
  }
  
  // Use the index to access keyword_str
  if (keyword_map[index].str != NULL) {
      newToken(++tokenCount, yylineno, keyword_str[index], yytext, "KEYWORD");
      return enum_val;
  } else {
      fprintf(stderr, "Error: Could not find string for keyword enum value %d\n", enum_val);
      exit(EXIT_FAILURE);
  }
}

{operator} {
  int enum_val = find_enum(yytext, operator_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized operator %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  
  // Find the index in the operator_map array
  int index = 0;
  while (operator_map[index].str != NULL) {
      if (operator_map[index].enum_val == enum_val) {
          break;
      }
      index++;
  }
  
  // Use the index to access operator_str
  if (operator_map[index].str != NULL) {
      newToken(++tokenCount, yylineno, operator_str[index], yytext, "OPERATOR");
      return enum_val;
  } else {
      fprintf(stderr, "Error: Could not find string for operator enum value %d\n", enum_val);
      exit(EXIT_FAILURE);
  }
}


{punc_mark} {
  int enum_val = find_enum(yytext, punc_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized punctuation %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  
  // Find the index in the punc_map array
  int index = 0;
  while (punc_map[index].str != NULL) {
      if (punc_map[index].enum_val == enum_val) {
          break;
      }
      index++;
  }
  
  // Use the index to access punc_str
  if (punc_map[index].str != NULL) {
      newToken(++tokenCount, yylineno, punc_str[index], yytext, "PUNCTUATION");
      return enum_val;
  } else {
      fprintf(stderr, "Error: Could not find string for enum value %d\n", enum_val);
      exit(EXIT_FAILURE);
  }
}


{float} {
    sscanf(yytext, "%f", &yylval.floatval);
    newToken(++tokenCount, yylineno, yytext, yytext, "FLOAT");
    return FLOAT;
}

{string} {
    yylval.str = new std::string(yytext);
    char* processed_string = processEscapeSequences(yytext);
    newToken(++tokenCount, yylineno, yytext, yytext, "STRING");
    free(processed_string);  // Free the processed string
    return STRING;
}

{comment} {
    newToken(++tokenCount, yylineno, yytext, yytext, "SINGLE_LINE_COMMENT");
    return SINGLE_LINE_COMMENT;
}
{id} {
    yylval.str = new std::string(yytext);
    newToken(++tokenCount, yylineno, yytext, yytext, "ID");
    return IDENTIFIER;
}
. {
    fprintf(stderr, "Error: Undefined input %s in line %d\n", yytext, yylineno);
}

%%

/* Create a new token and append it to the list*/
void newToken(int num, int line, const char *value, const char *rawV, const char *type) {
    alpha_token_t* token = (alpha_token_t*)malloc(sizeof(alpha_token_t));
    if (!token) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    // Duplicating the strings to avoid issues with pointer referencing
    token->value = strdup(value);   // Allocating new memory for the value string
    token->rawV = strdup(rawV);     // Allocating new memory for the raw value string
    token->type = strdup(type);     // Allocating new memory for the type string
    token->num = num;
    token->line = line;
    token->next = NULL;
    token->prev = NULL;

    if (head == NULL) {
        head = token;  // First token becomes the head
    } else {
        alpha_token_t* iter = head;
        while (iter->next != NULL) {
            iter = iter->next;  // Traverse to the end of the list
        }
        iter->next = token;    // Append token at the end of the list
        token->prev = iter;    // Set the previous pointer of the new token
    }

    return ;
}


int find_enum(const char *text, TokenMap *map) {
    if (!text || !map) {
        printf("NULL pointer passed to find_enum\n");
        return -1;
    }
    
    int i = 0;
    while (map[i].str != NULL) {
        // Check for pointer validity before strcmp
        if (strcmp(text, map[i].str) == 0) {
            return map[i].enum_val;
        }
        i++;
    }
    printf("  NO MATCH FOUND\n");
    return -1; // Not found
}

int getTokenType(const char* type) {
    if (strcmp(type, "STRING") == 0) return STRING;
    if (strcmp(type, "ID") == 0) return IDENTIFIER;
    if (strcmp(type, "KEYWORD") == 0) return KEYWORD;
    if (strcmp(type, "OPERATOR") == 0) return OPERATOR;
    if (strcmp(type, "PUNCTUATION") == 0) return PUNCT_MARK;
    if (strcmp(type, "COMMENT") == 0) return COMMENT;
    if (strcmp(type, "INT") == 0) return INTEGER; 
    if (strcmp(type, "FLOAT") == 0) return FLOAT;
    if (strcmp(type, "BLOCK_COMMENT") == 0) return BLOCK_COMMENT;
    if (strcmp(type, "SINGLE_LINE_COMMENT") == 0) return SINGLE_LINE_COMMENT;
    if (strcmp(type, "NESTED_COMMENT") == 0) return NESTED_COMMENT;
    
    // If no match, return UNKNOWN (can be used for debugging or error handling)
    return UNKNOWN;
}
char* processEscapeSequences(const char* str) {
    int len = strlen(str);
    char* result = (char*)malloc(len + 1);
    if (!result) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int j = 0;
    for (int i = 0; i < len; ++i) {
        if (str[i] == '\\' && i + 1 < len) {
            // Handle escape sequences
            switch (str[i + 1]) {
                case 'n':
                    result[j++] = '\n';  // Newline
                    i++;  // Skip the 'n'
                    break;
                case 't':
                    result[j++] = '\t';  // Tab
                    i++;  // Skip the 't'
                    break;
                case '\\':
                    result[j++] = '\\';  // Backslash
                    i++;  // Skip the second backslash
                    break;
                case '"':
                    result[j++] = '"';   // Quote
                    i++;  // Skip the quote
                    break;
                default:
                    result[j++] = str[i];  // Copy other characters
                    break;
            }
        } else {
            result[j++] = str[i];  // Copy normal characters
        }
    }
    result[j] = '\0';  // Null-terminate the result string
    return result;
}
void handleComment(const char* commentType) {
    char currentChar, nextChar;

    // Save the line where the comment begins
    int commentStartLine = yylineno;

    // Buffer to store line range as a string
    char lineRange[20];

    // Loop through the input until we hit EOF, checking for closing block comment (*/) or new nested comment (/*)
    while ((currentChar = yyinput()) != EOF) {
        switch (currentChar) {

        case '*':
            nextChar = yyinput();
            if (nextChar == '/') {
                // Found the closing (*/) of the block comment

                // Format the line range string (e.g., "9-14")
                snprintf(lineRange, sizeof(lineRange), "%d-%d", commentStartLine, yylineno);

                // Record the token and return
                newToken(++tokenCount,commentStartLine, commentType, lineRange,"COMMENT");
                return;
            } else {
                unput(nextChar);
            }
            break;

        case '/':
            nextChar = yyinput();
            if (nextChar == '*') {
                // Nested comment detected, recursively handle it
                handleComment("NESTED_COMMENT");
            } else {
                unput(nextChar);
            }
            break;

        default:
            continue;
        }
    }

    // If EOF is reached and the comment is still not closed
    printf("Error:\n\tUnterminated comment at line: %d\n", commentStartLine);
    return;
}
void printToken(FILE* stream, alpha_token_t* token, const char* additional_info) {
    
    fprintf(stream, "%d: #%d \"%s\" %s %s %s\n", token->line, token->num, token->rawV, token->type, token->value, additional_info);
    return;
}

// Function to handle string tokens and escape sequences
void printStringToken(FILE* stream, alpha_token_t* token) {

    char* processed_content = processEscapeSequences(token->rawV);
    fprintf(stream, "%d: #%d %s %s %s <-char*\n", token->line, token->num, token->rawV, token->type, processed_content);
    free(processed_content);
    return;
}

// General print function
void Print(FILE* stream) {
    fprintf(stream, "\n\n=======================Lexical Analysis==========================\n\n");
    alpha_token_t* current = head;  // Assuming head is the first token

    while (current) {
        // Get the token type based on the token's type string
        int type = getTokenType(current->type);

        // Print token based on its type
        switch (type) {
            case STRING:
                printStringToken(stream, current);
                break;
            case IDENTIFIER:
                printToken(stream, current, "<-char*");
                break;
            case KEYWORD:
                printToken(stream, current, "<-keyword>");
                break;
            case OPERATOR:
                printToken(stream, current, "<-operator>");
                break;
            case PUNCT_MARK:
                printToken(stream, current, "<-punctuation>");
                break;
            case COMMENT:
                printToken(stream, current, "<-comment>");
                break;
            case INTEGER:
                printToken(stream, current, "<-integer");
                break;
            case FLOAT:
                printToken(stream, current, "<-float>");
                break;
            case BLOCK_COMMENT:
                printToken(stream, current, "<-block_comment>");
                break;
            case SINGLE_LINE_COMMENT:
                printToken(stream, current, "<-single_line_comment>");
                break;
            case NESTED_COMMENT:
                printToken(stream, current, "<-nested_comment>");
                break;
            default:
                // Print error for unknown type
                fprintf(stream, "Error: Unknown token type\n");
                break;
        }

        current = current->next;  // Move to the next token
    }
    return;
}

/* Free the list */
void freeList(){
    alpha_token_t* iter = head;
    alpha_token_t* temp;
    while(iter != NULL){
        temp = iter;
        iter = iter->next;
        free(temp);
    }
    return;
}
