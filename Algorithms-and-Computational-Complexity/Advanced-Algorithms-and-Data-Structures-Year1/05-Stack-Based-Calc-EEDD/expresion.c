
/**
 *	MODULO: expresion
 *	FICHERO: expresion.h
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Este modulo gestiona el almacen de la expresion postfija como
 * una cola de un ´unico uso
 */
#include "expresion.h"
#include <stdio.h>
#include <stdlib.h>

// Crea una expresion e sin elementos
/**
 * ACCION: expresionNula
 * ENTRADA: una Expresion
 *	REQUISITOS: la expresion no está inicializada
 * SALIDA: Inicializa la expresion sin elementos
 */
void expresionNula (Expresion *e) {
    e -> izq = 0;
    e -> der = 0;
}


// Aniade el simbolo x al final de la expresion e
/**
 * ACCION: aniadeSimbolo
 * ENTRADA: una Expresion y un Simbolo
 *	REQUISITOS: la Expresion está inicializada y no está llena
 * MODIFICA: Añade el Simbolo como al final de la expresion
 */
void aniadeSimbolo (Expresion *e, Simbolo x){
    e -> s[e->der] = x;
    e -> der++;
}


// Elimina el primer simbolo de la expresion e
/**
 * ACCION: eliminaSimbolo
 * ENTRADA: una Expresion
 *	REQUISITOS: la Expresion está inicializada y no está vacía
 * MODIFICA: Elimina el primer simbolo de la Expresion
 */
void eliminaSimbolo (Expresion *e){
    e -> izq++;
}


// Obtiene en x el primer simbolo de la expresion e
/**
 * ACCION: primerSimbolo
 * ENTRADA: una Expresion y un Simbolo
 *	REQUISITOS: la expresion está inicializada y no está vacía
 * MODIFICA: Copia en simbolo el primer simbolo de la expresion
 */
void primerSimbolo (Expresion e, Simbolo *x){
    *x = e.s[e.izq];
}


// Indica si la expresion e no tiene elementos
/**
 * FUNCION: expresionVacia
 * ENTRADA: una expresion
 *	REQUISITOS: la expresion está inicializada
 * SALIDA: Devuelve true si la expresion está vacía
 */
bool expresionVacia (Expresion e){// dev b: booleano;
    return e.izq == e.der;
}
