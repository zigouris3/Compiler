/* Flex option to only read from one file at a time */
%option noyywrap

/* Flex option to keep count of the line number */
%option yylineno

%{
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
    unsigned int num;
    unsigned int line;
    char* value;
    char* rawV;
    char* type;
    struct alpha_token_t *next;
    struct alpha_token_t *prev;
};

/* First token and and the counter of the tokens */
alpha_token_t *head = NULL; 
int tokenCount=0;

/* Create a new token and append it to the list*/
void newToken(int num, int line,char *value, char *rawV,char *type){
    alpha_token_t* token = (alpha_token_t*)malloc(sizeof(alpha_token_t));
    if (!token) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    token->num = num;
    token->line = line;
    token->value = value;
    token->rawV = rawV;
    token->type = type;
    token->next = NULL;
    token->prev = NULL;

    if (head == NULL) {
        head = token;
    } else {
        alpha_token_t* iter = head;
        while (iter->next != NULL) {
            iter = iter->next;
        }
        iter->next = token;
        token->prev = iter;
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
}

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

typedef struct {
    const char *str;
    int enum_val;
} TokenMap;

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
float {digit}*\.{digit}*
keyword while|for|if|else|and|not|nil|or|true|false|local|function|continue|break|return
operator =|==|!=|>=|<=|<|>|\+|\+\+|--|-=|\+=|\/|\*|-|%|\*=|\/=
punc_mark \{|\}|\[|\]|\(|\)|;|,|:|::|\.|\.\.
delim [ \n\t\v\r]
string \"(\\.|[^\"])*\"  
comment \/\/.*



%%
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
  newToken(++tokenCount, yylineno, "KEYWORD", yytext, keyword_str[enum_val]);
}


{operator} {
  int enum_val = find_enum(yytext, operator_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized operator %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno, "OPERATOR", yytext, operator_str[enum_val]);
}


{punc_mark} {
  int enum_val = find_enum(yytext, punc_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized punctuation %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno, "PUNCTUATION", yytext, punc_str[enum_val]);
}

{id} {
    newToken(++tokenCount, yylineno, yytext, yytext, "ID");
}

{float} {
    newToken(++tokenCount, yylineno, yytext, yytext, "FLOAT");
}

{string} {
    char* processed_string = processEscapeSequences(yytext);
    newToken(++tokenCount, yylineno, yytext, yytext, "STRING");
    printf("%d: #%d \"%s\" %s \"%s\" <-char*\n", yylineno, tokenCount, yytext, "STRING", processed_string);
    free(processed_string);  // Free the processed string
}

{comment} {
    newToken(++tokenCount, yylineno, yytext, yytext, "COMMENT");
}

. {
    fprintf(stderr, "Error: Undefined input %s in line %d\n", yytext, yylineno);
    exit(EXIT_FAILURE);
}

%%

/* Create a new token and append it to the list*/
void newToken(int num, int line,char *value, char *rawV,char *type){
    alpha_token_t* token = (alpha_token_t*)malloc(sizeof(alpha_token_t));
    if (!token) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    token->num = num;
    token->line = line;
    token->value = value;
    token->rawV = rawV;
    token->type = type;
    token->next = NULL;
    token->prev = NULL;

    if (head == NULL) {
        head = token;
    } else {
        alpha_token_t* iter = head;
        while (iter->next != NULL) {
            iter = iter->next;
        }
        iter->next = token;
        token->prev = iter;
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
}
int find_enum(const char *text, TokenMap *map) {
    for (int i = 0; map[i].str != NULL; i++) {
        if (strcmp(text, map[i].str) == 0) {
            return map[i].enum_val;
        }
    }
    return -1; // Not found
}


// Function to map string type to TokenType enum
TokenType getTokenType(const char* type) {
    if (strcmp(type, "STRING") == 0) return STRING;
    if (strcmp(type, "IDENTIFIER") == 0) return IDENTIFIER;
    if (strcmp(type, "KEYWORD") == 0) return KEYWORD;
    if (strcmp(type, "OPERATOR") == 0) return OPERATOR;
    if (strcmp(type, "PUNCT_MARK") == 0) return PUNCT_MARK;
    if (strcmp(type, "COMMENT") == 0) return COMMENT;
    if (strcmp(type, "INTEGER") == 0) return INTEGER;
    if (strcmp(type, "FLOAT") == 0) return FLOAT;
    if (strcmp(type, "BLOCK_COMMENT") == 0) return BLOCK_COMMENT;
    if (strcmp(type, "SINGLE_LINE_COMMENT") == 0) return SINGLE_LINE_COMMENT;
    if (strcmp(type, "NESTED_COMMENT") == 0) return NESTED_COMMENT;
    return UNKNOWN;
}

void printToken(FILE* stream, alpha_token_t* token, const char* additional_info) {
    // Using the correct struct field names
    fprintf(stream, "%d: #%d \"%s\" %s %s %s\n", token->line, token->num, token->rawV, token->type, token->value, additional_info);
}

// Function to handle string tokens and escape sequences
void printStringToken(FILE* stream, alpha_token_t* token) {
    // Using the correct struct field names
    char* processed_content = processEscapeSequences(token->rawV);
    fprintf(stream, "%d: #%d %s %s %s <-char*\n", token->line, token->num, token->rawV, token->type, processed_content);
    free(processed_content);
}

// General print function
void Print(FILE* stream) {
    fprintf(stream, "\n\n=======================Lexical Analysis==========================\n\n");
    alpha_token_t* current = head;

    while (current) {
        TokenType type = getTokenType(current->type);

        switch (type) {
            case STRING:
                printStringToken(stream, current);
                break;
            case IDENTIFIER:
                printToken(stream, current, "<-char*");
                break;
            case KEYWORD:
            case OPERATOR:
            case PUNCT_MARK:
            case COMMENT:
                printToken(stream, current, "<-enumerated");
                break;
            case INTEGER:
                printToken(stream, current, "<-integer");
                break;
            case FLOAT:
                printToken(stream, current, "<-float");
                break;
            case BLOCK_COMMENT:
                printToken(stream, current, "<-block_comment");
                break;
            case SINGLE_LINE_COMMENT:
                printToken(stream, current, "<-single_line_comment");
                break;
            case NESTED_COMMENT:
                printToken(stream, current, "<-nested_comment");
                break;
            default:
                // For debugging if no type matched
                fprintf(stream, "Error in printing\n");
                break;
        }
        current = current->next;
    }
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

%}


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



%%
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
  newToken(++tokenCount, yylineno, "KEYWORD", yytext, keyword_str[enum_val]);
}


{operator} {
  int enum_val = find_enum(yytext, operator_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized operator %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno, "OPERATOR", yytext, operator_str[enum_val]);
}


{punc_mark} {
  int enum_val = find_enum(yytext, punc_map);
  if (enum_val == -1) {
      fprintf(stderr, "Error: Unrecognized punctuation %s\n", yytext);
      exit(EXIT_FAILURE);
  }
  newToken(++tokenCount, yylineno, "PUNCTUATION", yytext, punc_str[enum_val]);
}

{id} {
    newToken(++tokenCount, yylineno, yytext, yytext, "ID");
}

{float} {
    newToken(++tokenCount, yylineno, yytext, yytext, "FLOAT");
}

{string} {
    char* processed_string = processEscapeSequences(yytext);
    newToken(++tokenCount, yylineno, yytext, yytext, "STRING");
    printf("%d: #%d \"%s\" %s \"%s\" <-char*\n", yylineno, tokenCount, yytext, "STRING", processed_string);
    free(processed_string);  // Free the processed string
}

{comment} {
    newToken(++tokenCount, yylineno, yytext, yytext, "COMMENT");
}

. {
    fprintf(stderr, "Error: Undefined input %s in line %d\n", yytext, yylineno);
    exit(EXIT_FAILURE);
}

%%