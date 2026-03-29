#ifndef JR_PILA_DE_SIMBOLOS_H
#define JR_PILA_DE_SIMBOLOS_H
/**
 *	MODULO: pilaDeSimbolos
 *	FICHERO: pilaDeSimbolos.h
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Este módulo exporta la funcionalidad necesaria para implementar
 * 	una pila simbolos. Utiliza una implementacion estática contigua. El tipo es
 * 	asignable
 **/
	//Headers necesarios para la compilación
#include <stdbool.h>
#include "simbolos.h"
/* Dimensión máxima del array */
#define TAMANIO_PILA_DE_SIMBOLOS 100
/**
 * Definición del tipo PilaDeSimbolos
 */
typedef struct pilaDeSimbolos{
	int cima; // Desplazamiento para alcanzar el elemento de la cima
	Simbolo valores[TAMANIO_PILA_DE_SIMBOLOS];
} PilaDeSimbolos;
	// Prototipos de la funcionalidad exportada
/**
 * ACCION: nuevaPilaDeSimbolos
 * ENTRADA: una pila de enteros
 *	REQUISITOS: la pila no está inicializada
 * SALIDA: Inicializa la pila como una pila de enteros sin elementos
 */
void nuevaPilaDeSimbolos(PilaDeSimbolos *);
/**
 * ACCION: apilarPilaDeSimbolos
 * ENTRADA: una pila de enteros y un entero
 *	REQUISITOS: la pila está inicializada y no está llena
 * MODIFICA: Añade el entero como la cima de la pila
 */
void apilarPilaDeSimbolos(PilaDeSimbolos *, Simbolo);
/**
 * ACCION: desapilarPilaDeSimbolos
 * ENTRADA: una pila de enteros
 *	REQUISITOS: la pila está inicializada y no está vacía
 * MODIFICA: Elimina el elemento más nuevo de la pila
 */
void desapilarPilaDeSimbolos(PilaDeSimbolos *);
/**
 * ACCION: cimaPilaDeSimbolos
 * ENTRADA: una pila de enteros y un entero
 *	REQUISITOS: la pila está inicializada y no está vacía
 * MODIFICA: Copia en elentero el elemento más nuevo de la pila
 */
void cimaPilaDeSimbolos(PilaDeSimbolos, Simbolo *);
/**
 * ACCION: esNulaPilaDeSimbolos
 * ENTRADA: una pila de enteros
 *	REQUISITOS: la pila está inicializada
 * SALIDA: Devuelve true si la pila está vacía
 */
bool esNulaPilaDeSimbolos(PilaDeSimbolos);
#endif //JR_PILA_DE_SIMBOLOS_H
