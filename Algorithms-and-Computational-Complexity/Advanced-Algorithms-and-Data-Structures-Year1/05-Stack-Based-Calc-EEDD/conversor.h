#ifndef JR_CONVERSOR_H
#define JR_CONVERSOR_H

/**
 *	MODULO: conversor
 *	FICHERO:conversor.h
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Aniade la funcionalidad de conversion
 * de una expresion de notacion infija a notacion postfija
 */
	//Headers necesarios para la compilación
#include "operadores.h"
#include "expresion.h"
#include "pilaDeSimbolos.h"
#include "simbolos.h"
/**
 * ACCION: transformaPolonesa
 * ENTRADA: una cadena y una expresion
 * SALIDA: Devuelve la expresion transformada de infica a
 * postfija
 */
void transformaPolonesa (char *, Expresion *);
//accion transformaPolonesa (ent ein: cadena; sal eout: expresion);

	#endif //JR_CONVERSOR_H
