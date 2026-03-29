#include<stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "colaDobleCaracteres.h"

#include "pilaEnterosDinamica.h"
typedef char tabla[100];
void primera(tabla );
void segunda(tabla );
void primeraD(tabla );
bool esVocal(char);
int main(){
	tabla t;
	strcpy(t, "Anacleto, agente secreto");
// 	printf("Introduce la frase a codificar: ");
// 	scanf("%[^\n]", t);
// 	printf("\n\n");
	printf("ORIGINAL: %s \n", t);
	primera(t);
	printf("TRAS PRIMERA: %s \n", t);
	segunda(t);
	printf("TRAS SEGUNDA: %s \n", t);

	printf("A DECODIFICAR \n");
	primeraD(t);
	printf("TRAS PRIMERA: %s \n", t);
	primera(t);
	printf("TRAS SEGUNDA: %s \n", t);

}

bool esVocal(char c) {
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

void primera(tabla t){
	int i = 0;
	int indice = 0;
	tipoPila p;
	nuevaPila (&p);
	char aux_c;
	tabla aux;
	strcpy(aux,t);
	while (t[i] != '\0') {
		if (esVocal(t[i])) {
			while(!esNulaPila(p)){
				aux_c = cima(p);
				desapilar(&p);
				aux[indice] = aux_c;
				indice++;
			}
			aux[indice] = t[i];
			indice++;
		}
		else {
			apilar (&p, t[i]);
		}
		i++;
	}
	strcpy(t,aux);

}

void segunda(tabla t){
	tipoColaDoble cola;
	int i = 0;
	tabla aux;
	nuevaColaDoble(&cola);
	strcpy(aux,t);
	while (t[i] != '\0') {
		encolarPrimero(&cola, t[i]);
		i++;
	}
	i=0;
	while (!esNulaColaDoble(cola)){

		aux[i] = elemUltimo(cola);
		desencolarUltimo(&cola);
		i++;
		if((!esNulaColaDoble(cola))){
			aux[i] = elemPrimero(cola);
			desencolarPrimero(&cola);
			i++;
		}

    }
	strcpy(t,aux);
}
void primeraD(tabla t){
	tipoColaDoble cola;
	int i = 0, N;
	tabla aux;
	N = strlen(t) - 1;
	nuevaColaDoble(&cola);
	strcpy(aux,t);
	while (t[i] != '\0') {
		encolarPrimero(&cola, t[i]);
		i++;
	}
	i=0;
	while (i<=N/2){
		aux[i] = elemUltimo(cola);
		desencolarUltimo(&cola);

		if((!esNulaColaDoble(cola))){
			aux[N-i] = elemUltimo(cola);
			desencolarUltimo(&cola);

		}
		i++;
    }
	strcpy(t,aux);
}

