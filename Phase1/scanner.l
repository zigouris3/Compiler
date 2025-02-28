%{
/***
Authors:    Dimitris Zigouris csd4631
            Kiriaki Palasidi  csd3815
            Giorgos Arvanitis csd4592
***/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define YY_DECL int alpha_yylex(void* ylval)

/* The struct of the tokens and their necessary functions */
typedef struct token_t{
    unsigned int num;
    unsigned int line;
    char* value;
    char* rawV;
    char* type;
    struct alpha_token_t *next;
    struct alpha_token_t *prev;
}alpha_token_t;

/* First token and and the counter of the tokens */
alpha_token_t *head=NULL;
int tokenCount=0;

/* Create a new token */
alpha_token_t* newToken(int num, int line,char *value, char *rawV, char *type){
    alpha_token_t* token = (alpha_token_t*)malloc(sizeof(alpha_token_t));
    token->num = num;
    token->line = line;
    token->value = value;
    token->rawV = rawV;
    token->type = type;
    token->next = NULL;
    token->prev = NULL;
    return token;
}

/* Append a token to the list */
void appendToken(alpha_token_t *token){
    if(head == NULL){
        head = token;
        return;
    }
    alpha_token_t* iter = head;
    while(iter->next != NULL){
        iter = iter->next;
    }
    iter->next = token;
    token->prev = iter;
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

%}