#ifndef JR_EXPRESION_H
#define JR_EXPRESION_H
/**
 *	MODULO: expresion
 *	FICHERO: expresion.h
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Este modulo gestiona el almacen de la expresion postfija como
 * una cola de un ´unico uso
 */
	//Headers necesarios para la compilación
#include <stdbool.h>
#include "simbolos.h"
/* Dimensión máxima del array */
#define TAMANIO_EXPRESION 100

/**
 * Definición del tipo expresion
 */

typedef struct{
    int izq, der; // izq izquierda der derecha para llevar donde esta el principio y el final.
    Simbolo s[TAMANIO_EXPRESION];
}Expresion;

// Crea una expresion e sin elementos
/**
 * ACCION: expresionNula
 * ENTRADA: una Expresion
 *	REQUISITOS: la expresion no está inicializada
 * SALIDA: Inicializa la expresion sin elementos
 */
void expresionNula (Expresion *);


// Aniade el simbolo x al final de la expresion e
/**
 * ACCION: aniadeSimbolo
 * ENTRADA: una Expresion y un Simbolo
 *	REQUISITOS: la Expresion está inicializada y no está llena
 * MODIFICA: Añade el Simbolo como al final de la expresion
 */
void aniadeSimbolo (Expresion *, Simbolo x);


// Elimina el primer simbolo de la expresion e
/**
 * ACCION: eliminaSimbolo
 * ENTRADA: una Expresion
 *	REQUISITOS: la Expresion está inicializada y no está vacía
 * MODIFICA: Elimina el primer simbolo de la Expresion
 */
void eliminaSimbolo (Expresion *);


// Obtiene en x el primer simbolo de la expresion e
/**
 * ACCION: primerSimbolo
 * ENTRADA: una Expresion y un Simbolo
 *	REQUISITOS: la expresion está inicializada y no está vacía
 * MODIFICA: Copia en simbolo el primer simbolo de la expresion
 */
void primerSimbolo (Expresion , Simbolo *);


// Indica si la expresion e no tiene elementos
/**
 * ACCION: expresionVacia
 * ENTRADA: una expresion
 *	REQUISITOS: la expresion está inicializada
 * SALIDA: Devuelve true si la expresion está vacía
 */
bool expresionVacia (Expresion);// dev b: booleano;



#endif //JR_EXPRESION_H
