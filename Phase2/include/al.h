#ifndef _AL_H_
#define _AL_H_
#define YY_DECL int alpha_yylex(void* ylval)

#include <stdio.h>  // Add this for FILE*

// Define the complete structure instead of just forward-declaring it
struct alpha_token_t {
    int line;
    char* type;
    char* value;
    char* rawValue;  // Based on usage in lexer_adapter
    struct alpha_token_t* next;
};

typedef struct alpha_token_t alpha_token_t;
typedef struct TokenMap TokenMap;

extern FILE* yyin;
extern alpha_token_t *head;

int alpha_yylex(void* ylval);

char* processEscapeSequences(const char* str);
void handleComment(char* commentType);

void newToken(int num, int line, char *value, char *rawV, char *type);
int find_enum(const char *text, TokenMap *map);

void printToken(FILE* stream, alpha_token_t* token, const char* additional_info);
void printStringToken(FILE* stream, alpha_token_t* token);
void Print(FILE* stream);
void freeList();

#endif // _AL_H_