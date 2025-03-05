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
#include "include/al.h"
#define YY_DECL int alpha_yylex(void* ylval)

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

/* First token and and the counter of the tokens */
alpha_token_t *head = NULL; 
int tokenCount = 0;

enum keywords {
    IF, ELSE, WHILE, FOR, FUNCTION, RETURN, BREAK, CONTINUE,
    AND, NOT, OR, LOCAL, TRUE, FALSE, NIL
};

enum operators {
    ASSIGN, PLUS, MINUS, MULTI, DIV, MOD, EQUAL, NEQUAL,
    INC, DEC, GT, LT, GTE, LTE
};

enum punc_mark {
    LAB, RAB, LB, RB, LP, RP, SEMI, COMMA, COLON, NS, DOT, DD
};

typedef enum {
    STRING,
    IDENTIFIER,
    KEYWORD,
    OPERATOR,
    PUNCT_MARK,
    COMMENT,
    INTEGER,
    FLOAT,
    BLOCK_COMMENT,
    SINGLE_LINE_COMMENT,
    NESTED_COMMENT,
    UNKNOWN
} TokenType;

char* keyword_str[] = {
    "IF", "ELSE", "WHILE", "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE",
    "AND", "NOT", "OR", "LOCAL", "TRUE", "FALSE", "NIL"
};
char* operator_str[] = {
    "ASSIGN", "PLUS", "MINUS", "MULTI", "DIV", "MOD", "EQUAL", "NEQUAL",
    "INC", "DEC", "GT", "LT", "GTE", "LTE"
};
 char* punc_str[] = {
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

%option noyywrap
%option yylineno
/* Create a STATE[sub-Lex] to handle comments */

%x COMMENT_STATE 

/*Regular expressions*/
letter [a-zA-Z]
digit [0-9]
underscore [_]
id {letter}({letter}|{digit}|{underscore})*
int {digit}+
float {digit}*\.{digit}*
keyword while|for|if|else|and|not|nil|or|true|false|local|function|continue|break|return
operator =|==|!=|>=|<=|<|>|\+|\+\+|--|-=|\+=|\/|\*|-|%|\*=|\/=
punc_mark \{|\}|\[|\]|\(|\)|;|,|:|::|\.|\.\.
delim [ \n\t\v\r]
string \"(\\.|[^\"])*\"  
comment \/\/.*

/*=====================================================================================================================================*/
%%

"/*"    { handleComment("BLOCK_COMMENT");}

{delim} {}
{int} {
   newToken(++tokenCount, yylineno, yytext, yytext, "INT");
    
}

{keyword} {
  int enum_val = find_enum(yytext, keyword_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized keyword %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno,keyword_str[enum_val] , yytext, "KEYWORD");
}


{operator} {
  int enum_val = find_enum(yytext, operator_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized operator %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno, operator_str[enum_val], yytext, "OPERATOR");
}


{punc_mark} {
  int enum_val = find_enum(yytext, punc_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized punctuation %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno,punc_str[enum_val] , yytext, "PUNCTUATION");
}


{float} {
    newToken(++tokenCount, yylineno, yytext, yytext, "FLOAT");
}

{string} {
    char* processed_string = processEscapeSequences(yytext);
    newToken(++tokenCount, yylineno, yytext, yytext, "STRING");
    free(processed_string);  // Free the processed string
}

{comment} {
    newToken(++tokenCount, yylineno, yytext, yytext, "SINGLE_LINE_COMMENT");
}
{id} {
    newToken(++tokenCount, yylineno, yytext, yytext, "ID");
}
. {
    fprintf(stderr, "Error: Undefined input %s in line %d\n", yytext, yylineno);
}

%%

/* Create a new token and append it to the list*/
void newToken(int num, int line, char *value, char *rawV, char *type) {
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
    for (int i = 0; map[i].str != NULL; i++) {
        if (strcmp(text, map[i].str) == 0) {
            return map[i].enum_val;
        }
    }
    return -1; // Not found
}

TokenType getTokenType(const char* type) {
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
void handleComment(char* commentType) {
    char currentChar, nextChar;

    // Save the line where the comment begins
    int commentStartLine = yylineno;

    // Buffer to store line range as a string
    char lineRange[20];

    // Loop through the input until we hit EOF, checking for closing block comment (*/) or new nested comment (/*)
    while ((currentChar = input()) != '\0') {
        switch (currentChar) {

        case '*':
            nextChar = input();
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
            nextChar = input();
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
}
void printToken(FILE* stream, alpha_token_t* token, const char* additional_info) {
    
    fprintf(stream, "%d: #%d \"%s\" %s %s %s\n", token->line, token->num, token->rawV, token->type, token->value, additional_info);
}

// Function to handle string tokens and escape sequences
void printStringToken(FILE* stream, alpha_token_t* token) {

    char* processed_content = processEscapeSequences(token->rawV);
    fprintf(stream, "%d: #%d %s %s %s <-char*\n", token->line, token->num, token->rawV, token->type, processed_content);
    free(processed_content);
}

// General print function
void Print(FILE* stream) {
    fprintf(stream, "\n\n=======================Lexical Analysis==========================\n\n");
    alpha_token_t* current = head;  // Assuming head is the first token

    while (current) {
        // Get the token type based on the token's type string
        TokenType type = getTokenType(current->type);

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
}
