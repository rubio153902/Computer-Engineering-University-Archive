#include "colaEnteros.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

void nuevaCola(tipoCola* c){
    c->ini = NULL;
    c->fin = NULL;

}

bool esNulaCola(tipoCola c){
    return c.ini == NULL || c.fin == NULL;
}

void encolar(tipoCola* c, tipoElementoCola elem){
    celdaCola* nuevo;
    nuevo = (celdaCola*)malloc(sizeof(celdaCola));
    nuevo->elem = elem;
    nuevo->sig = NULL;


    if (esNulaCola(*c)){

        c->ini = nuevo;
    }
    else{
        c->fin->sig = nuevo;
    }
    c->fin = nuevo;

}


void desencolar(tipoCola* c){
    if (esNulaCola(*c)){
        printf("No puedes desencolar de una cola NULA.\n");
    }else{
        celdaCola* aux;
        aux = c->ini;
        c->ini = c->ini->sig;
        free(aux);

    }
}

tipoElementoCola frente(tipoCola c){
    if (esNulaCola(c)){
        printf("No puedes ver el frente de una cola NULA.");
    }else{
        return c.ini->elem;
    }
}
