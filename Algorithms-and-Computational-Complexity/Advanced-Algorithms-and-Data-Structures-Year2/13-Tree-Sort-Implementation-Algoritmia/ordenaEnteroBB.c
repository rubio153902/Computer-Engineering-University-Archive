#include "arbolBinarioBusqueda.h"
#include <stdio.h>
#include <stdlib.h>

int main(){
	int elem;
	tipoArbolBB arbolBB;
	nuevoArbolBB(&arbolBB);

	printf("\nIntroduce los elementos para ordenar. 0 para terminar: ");
	scanf("%d", &elem);
	while (elem != 0){
		insertar(&arbolBB, elem);
		scanf("%d", &elem);
	}
	mostrarInorden(arbolBB);
    printf("\n");
}
