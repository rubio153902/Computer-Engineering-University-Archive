#include<stdio.h>
#include "arbolBin.h"
#include <stdlib.h>
#include <stdbool.h>
tipoArbolBin Armar(int *, int *, int , int , int *);
int main(){
    int max;
    printf("Introduce el maximo de numeros a introducir: ");
	scanf("%d", &max);
    int *pre = (int*)malloc(max * sizeof(int));
    int *inord = (int*)malloc(max * sizeof(int));
    tipoArbolBin a;
	nuevoArbolBin(&a);

    printf("Introduce la operacion preorden: ");
	for(int i=0;i<max;i++){
        scanf("%d", &pre[i]);
    }
    fflush(stdin);
    printf("Introduce la operacion inorden: ");
	for(int i=0;i<max;i++){
        scanf("%d", &inord[i]);
    }
    fflush(stdin);
    int apunta = 0;
    a = Armar(pre, inord, 0, max-1, &apunta);
    printf("El arbol en postorden es: ");
    postorden(a);
    printf("\n");
}


tipoArbolBin Armar(int *preord, int *inord, int ini, int fin, int *apunta){
    tipoArbolBin aIZQ, aDER;
	nuevoArbolBin(&aIZQ);
    nuevoArbolBin(&aDER);
    if(fin - ini == -1){
        return NULL;
    }else{
        int index = -1;
        for(int i=ini;i<=fin;i++){
            if(inord[i] == preord[*apunta]){
                index = i;
            }

        }
        if(index == -1){
            printf("LIADAA\n");
        }
        (*apunta)++;
        aIZQ = Armar(preord,inord, ini, index-1, apunta);
        aDER = Armar(preord,inord, index+1, fin, apunta);
        return construir(inord[index], aIZQ, aDER);

    }

}
