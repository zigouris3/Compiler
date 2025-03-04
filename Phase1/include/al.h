#ifndef _AL_H_
#define _AL_H_
#define YY_DECL int alpha_yylex(void* ylval)

typedef struct alpha_token_t alpha_token_t;
typedef struct TokenMap TokenMap;
extern FILE* yyin;
extern alpha_token_t *head;
extern int tokenCount;
int alpha_yylex(void* ylval);
char* processEscapeSequences(const char* str);
alpha_token_t* newToken(int num, int line, char *value, char *rawV, char *type);
void freeList();
void printToken(FILE* stream, alpha_token_t* token, const char* additional_info);
void printStringToken(FILE* stream, alpha_token_t* token);
void Print(FILE* stream);
char* processEscapeSequences(const char* str);
int find_enum(const char* text, TokenMap *map);


#endif // _AL_H_