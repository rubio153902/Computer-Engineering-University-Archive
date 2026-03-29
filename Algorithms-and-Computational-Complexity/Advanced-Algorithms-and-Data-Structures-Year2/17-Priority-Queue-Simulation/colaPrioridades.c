#include <stdlib.h>
#include <stdio.h>
#include "colaPrioridades.h"

void nuevaCola(tipoCola *c){
    c->ini = NULL;
    c->ultimo_prioritario = NULL;
    c->fin = NULL;
    c->n_prioritarios = 0;
    c->n_secundarios = 0;

}

bool hayPrioritarios(tipoCola c){
    return c.n_prioritarios != 0;

}
bool haySecundarios(tipoCola c){
    return c.n_secundarios != 0;
}

bool esNulaCola(tipoCola c){

    return c.ini == NULL;
}


int nPrioritarios(tipoCola c){
    return c.n_prioritarios;
}

int nSecundarios(tipoCola c){
    return c.n_secundarios;
}

tipoValorElemento frente(tipoCola c){
    return c.ini->elem;
}

void desencolar(tipoCola *c){
    if(!esNulaCola( *c)){
        celdaCola *aux;
        aux = c->ini;
        if(aux->prioridad){
            c->n_prioritarios -= 1 ;
            if(!hayPrioritarios(*c)){
                c->ultimo_prioritario = NULL;
            }
        }else{
            c->n_secundarios -= 1 ;

        }

        c->ini = c->ini->sig;
        if(c->ini == NULL){
            c->fin = NULL;
        }
        free(aux);
    }

}

void encolar(tipoCola *c, tipoValorElemento e, tipoPrioridadElemento prior){
    celdaCola *nuevo;
    nuevo = (celdaCola*)malloc(sizeof(celdaCola));
    nuevo->elem = e;
    nuevo->prioridad = prior;


    if(esNulaCola(*c)){
        nuevo->sig = NULL;
        c->ini = nuevo;
        c->fin = nuevo;
        if(prior){
            c->n_prioritarios += 1;
            c->ultimo_prioritario = nuevo;
        }else{
            c->n_secundarios += 1;

        }

    }else if(hayPrioritarios(*c)){
        if(prior){
            c->n_prioritarios += 1;
            nuevo->sig = c->ultimo_prioritario->sig;
            c->ultimo_prioritario->sig = nuevo;
            c->ultimo_prioritario = nuevo;
        }else{
            c->n_secundarios += 1;
            nuevo->sig = NULL;
            c->fin->sig = nuevo;
            c->fin = nuevo;
        }

    }else{
        if(prior){
            c->n_prioritarios += 1;
            nuevo->sig = c->ini;
            c->ini = nuevo;
            c->ultimo_prioritario = nuevo;
        }else{
            c->n_secundarios += 1;
            nuevo->sig = NULL;
            c->fin->sig = nuevo;
            c->fin = nuevo;
        }
    }
}
