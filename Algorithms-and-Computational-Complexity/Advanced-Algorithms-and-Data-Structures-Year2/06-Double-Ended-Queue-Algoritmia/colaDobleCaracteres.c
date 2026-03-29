#include "colaDobleCaracteres.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void nuevaColaDoble (tipoColaDoble *c) {
	c -> ini = NULL;
	c -> fin = NULL;
}

void encolarPrimero (tipoColaDoble *c, tipoElementoColaDoble elem) {
	celdaColaDoble *nueva;
	nueva = (celdaColaDoble*)malloc(sizeof(celdaColaDoble));
	nueva -> elem = elem;
	nueva -> ant = NULL;
	nueva -> sig = NULL;
	if (esNulaColaDoble(*c)) {
		c -> ini = nueva;
		c -> fin = nueva;
	}
	else {
		nueva -> sig = c -> ini;
		c -> ini -> ant = nueva;
		c -> ini = nueva;
	}
}

void encolarUltimo (tipoColaDoble *c, tipoElementoColaDoble elem) {
	celdaColaDoble *nueva;
	nueva = (celdaColaDoble*)malloc(sizeof(celdaColaDoble));
	nueva -> elem = elem;
	nueva -> ant = NULL;
	nueva -> sig = NULL;
	if (esNulaColaDoble(*c)) {
		c -> ini = nueva;
		c -> fin = nueva;
	}
	else {
		nueva -> ant = c -> fin;
		c -> fin -> sig = nueva;
		c -> fin = nueva;
	}
}

void desencolarPrimero (tipoColaDoble *c) {
	celdaColaDoble* aux;
	if (esNulaColaDoble(*c)) {
		printf("\nLa colaDoble no se puede desencolar más, ya es nula \n\n ");
	}
	else if (c -> ini -> sig == NULL) {
		c -> ini = NULL;
		c -> fin = NULL;
	}
	else {
		aux = c -> ini;
		c -> ini -> sig -> ant = NULL;
		c -> ini = c -> ini -> sig;
		free(aux);
	}
}

void desencolarUltimo (tipoColaDoble *c) {
	celdaColaDoble* aux;
        if (esNulaColaDoble(*c)) {
                printf("\nLa colaDoble no se puede desencolar más, ya es nula \n\n ");
        }
	else if (c -> ini -> sig == NULL) {
                c -> ini = NULL;
                c -> fin = NULL;
        }
	else {
		aux = c -> fin;
		c -> fin -> ant -> sig = NULL;
		c -> fin = c -> fin -> ant;
		free(aux);
	}
}

tipoElementoColaDoble elemPrimero (tipoColaDoble c) {
	if (esNulaColaDoble (c)) {
		printf("\nERROR: No existe frente de la cola NULA\n");
	}
	else {
		return (c.ini -> elem);
	}
}

tipoElementoColaDoble elemUltimo (tipoColaDoble c) {
        if (esNulaColaDoble (c)) {
                printf("\nERROR: No existe el elemento de la cola NULA\n");
        }
        else {
		return (c.fin -> elem);
        }
}


bool esNulaColaDoble (tipoColaDoble c) {
	return (c.ini == NULL);
}
