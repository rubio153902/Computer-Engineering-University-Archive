#ifndef JR_EVALUADOR_H
#define JR_EVALUADOR_H

/**
 *	MODULO: evaluador
 *	FICHERO: evaluador.h
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Este modulo Aniade la funcionalidad de la evaluaci´on de expresiones en
 * notacion postfija
 */
	//Headers necesarios para la compilación

#include "operadores.h"
#include "expresion.h"
#include "pilaDeEnteros.h"
#include "simbolos.h"


// Evalua la expresion en notacion postfija dada en e
// La expresion en e debe estar bien escrita y no ser nula
/**
 * FUNCION: evaluaPolonesa
 * ENTRADA: una expresion
 *	REQUISITOS: la expresion está inicializada y bien escrita
 * SALIDA: Evalua la expresion en notacion postfija dada en e
 */
int evaluaPolonesa (Expresion); //dev v: entero


//void eval(PilaDeEnteros *, Operador); NO SE PONE PORQUE NO LA EXPORTA.




#endif //JR_EVALUADOR_H
