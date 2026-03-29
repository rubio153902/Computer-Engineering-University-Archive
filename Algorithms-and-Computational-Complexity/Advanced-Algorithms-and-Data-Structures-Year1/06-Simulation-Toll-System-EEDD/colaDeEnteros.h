/*
    Modulo: colaDeEnteros.h
    Crado por: Javier Rubio
    Fecha: 29/04/2023
    Descripcion:
        Este modulo crea una cola de enteros
        Version: 1.0.0
*/
#ifndef JR_COLA_DE_ENTEROS_H
#define JR_COLA_DE_ENTEROS_H
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>


typedef struct celdaC{
    int elem;
    struct celdaC * sig;
}celdaCola;
typedef struct colaDeEnteros{
    celdaCola * ini;
    celdaCola * fin;
}ColaDeEnteros;
/*
    Accion: nuevaColaDeEnteros
    Salida: cola de enteros vacia
*/
void nuevaColaDeEnteros(ColaDeEnteros * c);
/*
    Accion: pideTurnoColaDeEnteros
    Entrada: c una cola de enteros y un entero x
    Salida: c cola de enteros incluyendo el entero x
*/
void pideTurnoColaDeEnteros(ColaDeEnteros * c, int x);
/*
    Accion: avanceColaDeEnteros
    Entrada: c una cola de enteros
    Salida: avanza en una posicion la cola c
*/
void avanceColaDeEnteros(ColaDeEnteros * c);
/*
    Accion: primeroColaDeEnteros
    Entrada: c una cola de enteros
    Salida: el entero x
*/
void primeroColaDeEnteros(ColaDeEnteros c, int * x);
/*
    Funcion booleana: esNulaColaDeEnteros
    Entrada:cola de enteros
    Salida: booleana que indica si la cola esta vacia o no
*/
bool esNulaColaDeEnteros(ColaDeEnteros c);

void errorColaDeEnteros(char s[]);
#endif //JR_COLA_DE_ENTEROS_H
