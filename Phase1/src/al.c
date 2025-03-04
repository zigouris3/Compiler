#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/al.h"

int main(int argc, char *argv[]){
     if(argc>1){
        yyin=fopen(argv[1],"r");
        /* if the given file is empty, return */
        if(yyin==NULL){
            fprintf(stderr,"Cannot read file: %s\n",argv[1]);
            return 1;
        }
    }
    /* if no file given, flex reads from stdin */
    else{
        yyin=stdin;
    }

    printf("=================================================================\n");
    printf("Lexicographical analysis of the given input is being processed...\n");
    printf("=================================================================\n\n");

    /*This calls the lexicographical analysis with the head of the list
    and will fill the list with all found tokens */
    alpha_yylex(head);

    /*Helper function to print the list of tokens*/
    Print(stdout);

    /*Free the memory allocated for the tokens in the list*/
    freeList();
    
    return 0;
}