/**
 *	MODULO: evaluador
 *	FICHERO: evaluador.c
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Este modulo Aniade la funcionalidad de la evaluaci´on de expresiones en
 * notacion postfija
 */

#include "evaluador.h"
/**
 * ACCION: eval
 * ENTRADA: una PilaDeEnteros y un Operador
 *	REQUISITOS: la pila está inicializada el operador tiene
 * un valor
 * SALIDA: Se evalua una operacion y se guarda el resultado
 * en la pila
 */
void eval(PilaDeEnteros *p,Operador op){
    int v1,v2;
    cimaPilaDeEnteros(*p,&v1);
    desapilarPilaDeEnteros(p);
    cimaPilaDeEnteros(*p,&v2);
    desapilarPilaDeEnteros(p);
    if (op == suma){
        v1 = v2 + v1;
    }
    else if(op == resta){
        v1 = v2 - v1;
    }
    else if(op == producto){
        v1 = v2 * v1;
    }
    else {//op = division
        v1 = v2 / v1;
    }
    apilarPilaDeEnteros(p,v1);
}

/**
 * FUNCION: evaluaPolonesa
 * ENTRADA: una expresion
 *	REQUISITOS: la expresion está inicializada y bien escrita
 * SALIDA: Evalua la expresion en notacion postfija
 * dada en e
 */
int evaluaPolonesa(Expresion e){
    int v;
    Simbolo x;
    PilaDeEnteros p;

    nuevaPilaDeEnteros(&p);
    while (!expresionVacia(e)){
        primerSimbolo(e,&x);
        if (esOperador(x)){
            eval(&p, operador(x));
        }
        else{
            apilarPilaDeEnteros(&p, valor(x));
        }
        eliminaSimbolo(&e);
    }
    cimaPilaDeEnteros(p,&v);
    return v;
}
