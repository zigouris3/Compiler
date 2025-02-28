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

/* Create a new token and append it to the list*/
void newToken(int num, int line,char *value, char *rawV, char *type){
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

%}


/*Regular expressions*/
letter [a-zA-Z]
digit [0-9]
underscore _*
id {letter}({letter}|{digit}|{underscore})*
int {digit}+
float {digit}*\.{digit}*
keyword while|for|if|else|and|not|nil|or|true|false|local|function|continue|break|return
operator =|==|!=|>=|<=|<|>|\+|\+\+|--|-=|\+=|\/|\*|-|%|\*=|\/=
punc_mark \{|\}|\[|\]|\(|\)|;|,|:|::|\.|\.\.
space   [\r\n \t\v]
string  \"[^\"\\]*(\\.[^\"\\]*)*\"
comment "/*"([^*]|\*+[^*/])*\*+"/"|\/\/.*


%%
{int} {
    newToken(++tokenCount, yylineno, yytext, yytext, "INT");
    return 1;
}