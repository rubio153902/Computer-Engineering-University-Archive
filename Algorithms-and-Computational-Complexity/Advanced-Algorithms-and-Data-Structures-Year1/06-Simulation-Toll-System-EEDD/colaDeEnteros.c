/*
    Modulo: colDeEnterosnteros.c
    Crado por: Javier Rubio
    Fecha: 29/04/2024
    Descripcion:
        Este modulo crea una cola de enteros
        Version: 1.0.0
*/
#include <stdlib.h> //Para conocer exit y malloc
#include "colaDeEnteros.h"
#include <stdio.h>
/*
    Accion: errorColaDeTElems
    Salida: indica si algun error en el modulo colas
*/
void errorColaDeEnteros(char s[])
{
    printf("\n\n\n ERROR EN EL MODULO COLAS: %s \n",s);
    while(true)
        exit(-1);
}
/*
    Accion: nuevaColaDeEnteros
    Salida: cola de enteros vacia
*/
void nuevaColaDeEnteros(ColaDeEnteros * c)
{
    c->ini = NULL;
    c->fin = NULL;
}
/*
    Accion: pideTurnoColaDeEnteros
    Entrada: c una cola de enteros y un entero x
    Salida: c cola de enteros incluyendo el entero x
*/
void pideTurnoColaDeEnteros(ColaDeEnteros * c,int x)
{
    celdaCola * q;
    if((q = malloc(sizeof(celdaCola)))==NULL)
        errorColaDeEnteros("no hay memoria para pideTurno");
    q -> elem = x;
    q -> sig = NULL;
    if(c->fin == NULL)
        c->ini = q;
    else
        c->fin->sig =q;
    c->fin = q;
}
/*
    Accion: avanceColaDeEnteros
    Entrada: c una cola de enteros
    Salida: avanza en una posicion la cola c
*/
void avanceColaDeEnteros(ColaDeEnteros * c)
{
    celdaCola * q;
    if (esNulaColaDeEnteros(*c))
        errorColaDeEnteros("avanzando en cola nula");
    q = c->ini;
    c->ini = c->ini->sig;
    if(c->ini == NULL)
        c->fin = NULL;
    free(q);
}
/*
    Accion: primeroColaDeEnteros
    Entrada: c una cola de enteros
    Salida: el entero x
*/
void primeroColaDeEnteros(ColaDeEnteros c,int *x)
{
    if(esNulaColaDeEnteros(c))
        errorColaDeEnteros("primero en cola nula");
    *x = c.ini->elem;
}
/*
    Funcion booleana: esNulaColaDeEnteros
    Entrada:cola de enteros
    Salida: booleana que indica si la cola esta vacia o no
*/
bool esNulaColaDeEnteros(ColaDeEnteros c)
{
    return(c.ini == NULL);
}
