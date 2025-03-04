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
#include "include\al.h"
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

int find_enum(const char *text, TokenMap *map) {
    for (int i = 0; map[i].str != NULL; i++) {
        if (strcmp(text, map[i].str) == 0) {
            return map[i].enum_val;
        }
    }
    return -1; // Not found
}

// A print function, that takes as a parameter the stream at which we want to print the output
void Print(FILE* stream) {
    fprintf(stream, "\n\n=======================Lexical Analysis==========================\n\n");
    // alpha_token_t* current = head;

    // while (current) {
    //     if (!strcmp(current->type, "STRING")) {
    //         char* processed_content = processEscapeSequences(current->raw_content);
    //         fprintf(stream, "%d: #%d %s %s %s <-char*\n", current->numline, current->numToken, current->raw_content, current->type, processed_content);
    //         free(processed_content);
    //     } else if (!strcmp(current->type, "IDENTIFIER")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-char*\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     } else if (!strcmp(current->type, "KEYWORD") || !strcmp(current->type, "OPERATOR") || !strcmp(current->type, "PUNCT_MARK") || !strcmp(current->type, "COMMENT")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-enumerated\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     } else if (!strcmp(current->type, "INTEGER")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-integer\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     }else if (!strcmp(current->type, "FLOAT")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-float\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     } else if (!strcmp(current->type, "BLOCK_COMMENT")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-block_comment\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     }else if (!strcmp(current->type, "SINGLE_LINE_COMMNENT")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-single_line_comment\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     }else if (!strcmp(current->type, "NESTED_COMMENT")) {
    //         fprintf(stream, "%d: #%d \"%s\" %s %s <-nested_comment\n", current->numline, current->numToken, current->raw_content, current->type, current->content);
    //     }else{
    //       // For debugging
    //       fprintf(stream,"Error in printing");
    //     }
    //     current = current->next;
    // }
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