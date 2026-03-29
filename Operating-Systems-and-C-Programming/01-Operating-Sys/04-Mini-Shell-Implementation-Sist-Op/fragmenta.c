#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fragmenta.h"

char** fragmenta(char* cadena){
    char* copia = (char*)malloc(sizeof(char)*(strlen(cadena)+1));
    strcpy(copia,cadena);
    int cant_p = 0;
    char* tok;
    tok = strtok(copia," ");
    for(tok; tok != NULL; tok = strtok(NULL," ")){
        cant_p++;
    }
    strcpy(copia,cadena);
    char** trozos = (char**)malloc(sizeof(char*)*(cant_p+1));
    trozos[cant_p] = NULL;
    int i =0;
    char* tok2;
    tok2 = strtok(copia," ");
    for(tok2; tok2 != NULL; tok2 = strtok(NULL," ")){
        trozos[i] = (char*)malloc(sizeof(char)*(strlen(tok2)+1));
        strcpy(trozos[i],tok2);
        i++;
    }
    free(copia);
    return trozos;
}

void borrarg(char** trozos){
    for(int i = 0; trozos[i] != NULL; i++)
        free(trozos[i]);
    free(trozos);
}
