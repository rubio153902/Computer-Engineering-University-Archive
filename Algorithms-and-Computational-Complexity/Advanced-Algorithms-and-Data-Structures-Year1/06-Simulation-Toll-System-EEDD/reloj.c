/*
    Modulo: reloj.c
    Crado por: Javier Rubio
    Fecha: 29/04/2024
    Descripcion:
        Este modulo trabaja con enteros y funciona como un reloj
        Version: 1.0.0
*/

#include "reloj.h"
#include <stdio.h>

/*
    Accion: aCero
    Salida: Pone a cero la cuenta del reloj r
*/
void aCero(Reloj *r)
{
   *r = 0;
}
/*
    Accion: tic
    Salida: Incrementa en uno la cuenta del reloj r
*/
void tic(Reloj* r)
{
   *r = *r + 1;
}
/*
    Funcion: instante
    Entrada: r de tipo Reloj
    Salida: Devuelve en i el valor en segundos de la cuenta del reloj r
*/
int instante(Reloj r)
{
   return r;
}

