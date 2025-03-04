#ifndef _AL_H_
#define _AL_H_
#define YY_DECL int alpha_yylex(void* ylval)

typedef struct alpha_token_t alpha_token_t;

extern FILE* yyin;
extern alpha_token_t *head;
int alpha_yylex(void* ylval);
char* processEscapeSequences(const char* str);
void freeList();
void Print(FILE* stream);
#endif // _AL_H_