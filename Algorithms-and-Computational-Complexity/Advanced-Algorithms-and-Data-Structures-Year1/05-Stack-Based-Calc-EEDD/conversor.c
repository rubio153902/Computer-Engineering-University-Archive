
/**
 *	MODULO: conversor
 *	FICHERO:conversor.c
 *	VERSION: 1.0.0
 *	HISTORICO:
 *		Creado por Javier Rubio Padilla el 09/04/24.
 * DESCRIPCION: Aniade la funcionalidad de conversion
 * de una expresion de notacion infija a notacion postfija
 */
#include "conversor.h"
#include <string.h>
#include <stdio.h>

/**
 * ACCION: decbin
 * ENTRADA: una cadena s, dos enteros i,n
 * SALIDA: n ha convertido un numero guardado en la cadena s
 * en un entero.
 */
void decbin(char *s, int *i, int *n){
    *n = 0;
    while (s[*i] >= '0' && s[*i] <= '9' && *i <= strlen(s)){
        *n = *n * 10 + (s[*i] - '0');
        *i = *i + 1;
    }
}

void colocaSimbolo(Simbolo y, Expresion *e, PilaDeSimbolos *p){
    Simbolo x;
    Operador a,b;

    if(!esOperador(y)){
        aniadeSimbolo(e, y);
    }
    else{
        cimaPilaDeSimbolos(*p ,&x);
        a = operador(x);
        b = operador(y);
        if( (a != dolar) || (b != dolar) ){
            if (precedenciaIzquierda(a)<precedenciaDerecha(b)){
                apilarPilaDeSimbolos(p, y);
            }
            else{
                while (precedenciaIzquierda(a)>precedenciaDerecha(b)){
                    aniadeSimbolo(e, x);
                    desapilarPilaDeSimbolos(p);
                    cimaPilaDeSimbolos(*p,&x);
                    a = operador(x);
                }
                if (precedenciaIzquierda(a) == precedenciaDerecha(b)){
                    desapilarPilaDeSimbolos(p);
                }
                else{
                    apilarPilaDeSimbolos(p,y);
                }
            }
        }
        else{
            desapilarPilaDeSimbolos(p);
        }
    }
}

void transformaPolonesa(char *ein, Expresion *eout){

    PilaDeSimbolos p;
    Simbolo a;
    int i,x, sal;

    expresionNula(eout);
    nuevaPilaDeSimbolos(&p);
    hazOperador(dolar,&a);
    apilarPilaDeSimbolos(&p,a);
    i = 0;
    sal = (int)strlen(ein);
    while (i < sal ){
        if( ein[i]== ' '){
            i= i+1;
        }
        else if (ein[i]== '+'){
            hazOperador(suma, &a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if (ein[i]== '-'){
            hazOperador(resta, &a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if (ein[i]== '*'){
            hazOperador(producto, &a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if (ein[i]== '/'){
            hazOperador(division,&a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if (ein[i]== '(') {
            hazOperador(parizqdo,&a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if( ein[i]== ')') {
            hazOperador(pardcho,&a);
            colocaSimbolo(a, eout, &p);
            i= i+1;
        }
        else if (ein[i] >= '0' && ein[i] <= '9') {
            decbin(ein, &i, &x);
            hazOperando(x,&a);
            colocaSimbolo(a, eout, &p);
        }
        else {
            i= i + 1;
        }
    }
    hazOperador(dolar, &a);
    colocaSimbolo(a, eout, &p);
}
