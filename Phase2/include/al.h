#ifndef _AL_H_
#define _AL_H_


typedef struct alpha_token_t alpha_token_t;
typedef struct TokenMap TokenMap;
extern alpha_token_t *head;



char* processEscapeSequences(const char* str);
void handleComment(const char* commentType);

void newToken(int num, int line, const char *value, const char *rawV, const char *type);

int find_enum(const char *text, TokenMap *map);

void printToken(FILE* stream, alpha_token_t* token, const char* additional_info);
void printStringToken(FILE* stream, alpha_token_t* token);
void Print(FILE* stream);
void freeList();


#endif // _AL_H_