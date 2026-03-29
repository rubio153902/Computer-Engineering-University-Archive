#include<stdio.h>
#include<stdlib.h>
#include "arbolBinarioBusqueda.h"

void nuevoArbolBB(tipoArbolBB *a){

    *a = NULL;
}
bool esVacio(tipoArbolBB a ){

    return a ==NULL;
}

void insertar(tipoArbolBB *a, tipoElementoArbolBusqueda elem){
    if(esVacio( *a )){
        celdaArbolBusqueda *nuevo;
		nuevo = (celdaArbolBusqueda*)malloc(sizeof(celdaArbolBusqueda));
		nuevo->elem = elem;
		nuevo->izda = NULL;
		nuevo->dcha = NULL;
		*a = nuevo;
    }else{
        if((*a)->elem > elem){ // IZQUIERDA
            insertar(&((*a) -> izda), elem);
        }else if((*a)->elem < elem){// derecha
            insertar(&((*a) -> dcha), elem);
        }
    }
}






void borrar(tipoArbolBB *arbolBB, tipoElementoArbolBusqueda e){

    if (!esVacio(*arbolBB)){
        if ((*arbolBB) -> elem > e)
            borrar(&((*arbolBB)->izda), e);
        else if ((*arbolBB)-> elem < e)
            borrar(&((*arbolBB) -> dcha),e);
        else{//arbol->elem == e
            if((*arbolBB)->izda == NULL && (*arbolBB)->dcha == NULL){
				celdaArbolBusqueda* aux;
				aux = *arbolBB;
				*arbolBB = NULL;
				free(aux);
			}
			else if((*arbolBB)->izda == NULL){
				celdaArbolBusqueda* aux;
				aux = *arbolBB;
				*arbolBB = (*arbolBB)->dcha;
				free(aux);
			}
			else if((*arbolBB)->dcha == NULL){
                celdaArbolBusqueda* aux;
				aux = *arbolBB;
				*arbolBB = (*arbolBB)->izda;
				free(aux);
            }
            else{
				celdaArbolBusqueda* aux;
				aux = (*arbolBB)->dcha;
				while(aux->izda != NULL)
					aux = aux -> izda;
				(*arbolBB)->elem = aux->elem;
				borrar(&(*arbolBB)->dcha, (*arbolBB)->elem);
			}

        }

    }else{
        printf("\n ARBOL VACIO IMPOSIBLE BORRAR \n");
    }


}





void mostrarPreorden(tipoArbolBB a){
    if(!esVacio(a)){
        printf("%d ", a->elem);

        mostrarPreorden(a -> izda);

        mostrarPreorden(a -> dcha);
    }
}

void mostrarInorden(tipoArbolBB a){
    if(!esVacio(a)){
        mostrarInorden(a -> izda);

        printf("%d ", a->elem);

        mostrarInorden(a -> dcha);
    }
}

void mostrarPostorden(tipoArbolBB a){
    if(!esVacio(a)){
        mostrarPostorden(a -> izda);

        mostrarPostorden(a -> dcha);

        printf("%d ", a->elem);
    }
}
