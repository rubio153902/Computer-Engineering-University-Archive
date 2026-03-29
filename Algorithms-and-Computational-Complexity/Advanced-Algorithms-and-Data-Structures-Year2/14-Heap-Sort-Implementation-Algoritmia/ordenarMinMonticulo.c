#include<stdio.h>
#include "minMonticulo.h"

int main(){
	tipoElementoMinMonticulo elem;
	tipoMinMonticulo mon;
	int numEl;
	printf("Introduce el numero maximo de elementos a ordenar: ");
	scanf("%d",&numEl);
	nuevoMinMonticulo(&mon,numEl);
	printf("\nIntroduce los elementos para ordenar. 0 para terminar: ");
	scanf("%d", &elem);
	while (elem != 0){
		insertarMinMonticulo(&mon, elem);
		scanf("%d", &elem);
	}

	while(!esVacio(mon)){
		elem = devolverRaiz(mon);
		printf("%d ", elem);
		eliminarElemento(&mon, elem);
	}
	printf("\n");
}
