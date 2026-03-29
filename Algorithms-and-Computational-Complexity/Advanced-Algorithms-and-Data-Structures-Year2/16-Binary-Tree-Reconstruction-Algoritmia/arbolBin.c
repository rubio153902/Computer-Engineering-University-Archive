#include "arbolBin.h"


void nuevoArbolBin(tipoArbolBin *a){
    *a = NULL;
}

bool esVacio(tipoArbolBin a){
    return a == NULL;
}

tipoArbolBin construir(tipoElementoArbolBin elem,
                       tipoArbolBin izda, tipoArbolBin dcha){
    celdaArbolBin *nuevo;
    nuevo = (celdaArbolBin*)malloc(sizeof(celdaArbolBin));
    nuevo -> elem = elem;
    nuevo -> izda = izda;
    nuevo -> dcha = dcha;
    return nuevo;
}

tipoElementoArbolBin devolverRaiz(tipoArbolBin a){
    if(esVacio(a))
		printf("\nERROR: un arbol vacio no tiene raiz\n");
    return a->elem; // tipoArbolBin es puntero
                    // por eso no es ., ESPABILA!!!!
}



void preorden(tipoArbolBin a){
    if(!esVacio(a)){
        printf("%d ", a->elem);

        preorden(a -> izda);

        preorden(a -> dcha);
    }
}

void inorden(tipoArbolBin a){
    if(!esVacio(a)){
        inorden(a -> izda);

        printf("%d ", a->elem);

        inorden(a -> dcha);
    }
}

void postorden(tipoArbolBin a){
    if(!esVacio(a)){
        postorden(a -> izda);

        postorden(a -> dcha);

        printf("%d ", a->elem);
    }
}
