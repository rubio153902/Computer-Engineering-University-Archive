/*
 * Modulo:implementa modulo palabras
 * FICHERO:palabras.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include "palabras.h"
#include <stdio.h>
#include <stdbool.h>

void prepararPalabra(palabra *p){
    (*p).longitud = 0;
}


void modificarCaracter(palabra p, int i, char c){
    p.letras[i] = c;

}

char consultarCaracter(palabra p, int i){
    return p.letras[i];
}

int longitudPalabra(palabra p){
    return p.longitud;
}

bool esPalabraVacia(palabra p){
    return longitudPalabra(p) == 0;
}

bool sonPalabrasIguales(palabra p1, palabra p2){
    int i;
    if(longitudPalabra(p1) == longitudPalabra(p2)){
        i = 0;
        while(i < longitudPalabra(p1) && consultarCaracter(p1, i) == consultarCaracter(p2, i)){
            i++;
        }
        return consultarCaracter(p1, i) == consultarCaracter(p2, i);
    }
    return false;
}


void saltarBlancos(FILE * f, char * c){
    *c = fgetc(f);
    while (!feof(f) && *c == ' ' && *c == '\n'){
        *c = fgetc(f);
    }
}

void copiarLetras(FILE *f, char c, palabra *p){
    (*p).longitud = 0;
    while (!feof(f) && c != ' ' && c != '\n'){
        (*p).letras[(*p).longitud] = c;
        (*p).longitud++;
        c = fgetc(f);

    }

    if(c != ' ' && c != '\n'){

        (*p).letras[((*p).longitud)] = c;
        (*p).longitud++;

    }
    (*p).letras[(*p).longitud] = '\0';

}

void leerPalabra(FILE *f, palabra *p){
    char c;
    prepararPalabra(p);
    if(!feof(f)){
        saltarBlancos(f, &c);
        copiarLetras(f, c, p);
    }
}
