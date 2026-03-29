#include<stdio.h>
#include "arbolBin.h"
#include "pilaEnterosDinamica.h"
#include <string.h>

int main(){
    char op[100];
    tipoArbolBin a;
    tipoPila p;
    tipoElementoPila elem1, elem2;
	nuevoArbolBin(&a);
    nuevaPila(&p);

    printf("Introduce la operacion postfija y sin espacios: ");
	scanf("%s", op);

	for(int i=0;i<strlen(op);i++){
        if(op[i] >= '0' && op[i] <= '9' ){//entonces es un numero
            a = construir(op[i],NULL,NULL);
            apilar(&p, a);
        }
        else{
            elem1 = cima(p);
            desapilar(&p);
            elem2 = cima(p);
            desapilar(&p);
            a = construir(op[i], elem2, elem1);
            apilar(&p, a);
        }
	}
	a = cima(p);
    desapilar(&p);
	inorden(a);
    printf("\n");
}
