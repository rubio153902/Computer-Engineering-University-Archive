/*
    Modulo: reloj.h
    Crado por: Javier Rubio
    Fecha: 29/04/2024
    Descripcion:
        Este modulo trabaja con enteros y funciona como un reloj
        Version: 1.0.0
*/
#ifndef JR_RELOJ_H
#define JR_RELOJ_H
#include <stdio.h>

typedef int Reloj;
/*
    Accion: aCero
    Salida: Pone a cero la cuenta del reloj r
*/
void aCero(Reloj *r);
/*
    Accion: tic
    Salida: Incrementa en uno la cuenta del reloj r
*/
void tic(Reloj* r);
/*
    Funcion: instante
    Entrada: r de tipo Reloj
    Salida: Devuelve en i el valor en segundos de la cuenta del reloj r
*/
int instante(Reloj r);
#endif//JR_RELOJ_H

