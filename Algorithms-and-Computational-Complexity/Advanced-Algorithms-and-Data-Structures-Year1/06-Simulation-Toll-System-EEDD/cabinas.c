/*
    Modulo: cabina.c
    Crado por: Javier Rubio
    Fecha: 06/05/2024s
    Descripcion:
        Este modulo trabaja como una cabina a la que le van llegando coches
        Version: 1.0.0
*/

#include <stdio.h>
#include "cabinas.h"
#include "ruleta.h"
/*
 * Accion: iniciarCab
 * Entrada: cabina cab y dos enteros min serv y maxserv
 * Salida: pone a 0 los calores de la cabina e incluye el minserv y el maxserv dado
*/
void iniciarCab(Cabina * cab, int tmin, int tmax)
{
    cab -> nCoches = 0;
    cab -> maxCoches = 0;
    cab -> servidos = 0;
    cab -> totalEsperado = 0;
    cab -> proxServ = 0;
    cab -> minServ = tmin;
    cab -> maxServ = tmax;
    nuevaColaDeEnteros (& cab->colaCoches);
}
/*
 * Accion: contarCoche
 * Entrada:cabina cab y un reloj r
 * Salida: se encarga de contar un coche si este ha llegado a la cabina
*/
void contarCoche(Cabina * cab, Reloj r)
{
    if (cab -> nCoches == 0)
        cab -> proxServ = instante (r) + distribucionLineal (cab->minServ , cab->maxServ);
    cab -> nCoches = cab -> nCoches + 1;
    if (cab -> nCoches > cab -> maxCoches)
        cab -> maxCoches = cab -> nCoches;
}
/*
 * Accion: encolarCoche
 * Entrada:cabina cab y un reloj r
 * Salida: añade un coche a la cola de enteros de la cabina
*/
void encolarCoche(Cabina * cab, Reloj r)
{
    contarCoche (cab, r);
    pideTurnoColaDeEnteros (&cab -> colaCoches, instante(r));
}
/*
 * Funcion: cuantosCoches
 * Entrada: un cabina cab
 * Salida: un entero que indica el numero de coches de la cabina
*/
int cuantosCoches(Cabina cab)
{
    int n;
    n = cab.nCoches;
    return n;
}
/*
 * Accion: servCabina
 * Entrada:cabina cab y un reloj r
 * Salida: hace avanzar los coche de la cola de enteros de la cabina
*/
void servCabina(Cabina *cab,Reloj r){
    int x;
    if(cab->proxServ==instante(r)){
        cab->servidos = cab->servidos + 1;
        primeroColaDeEnteros(cab->colaCoches,&x);
        avanceColaDeEnteros(&cab->colaCoches);
        cab->totalEsperado = cab->totalEsperado+(instante(r)-x);
        cab->nCoches = cab->nCoches - 1;
        if(cab->nCoches == 0){
            cab->proxServ = 0;
        }else{
            cab->proxServ = instante(r) + distribucionLineal(cab->minServ,cab->maxServ);
        }
    }
}

void mostrarCabina(Cabina cab,float *t){
    if(cab.servidos!=0){
        printf("\tTiempo medio esperado: %f\n",cab.totalEsperado/(float)cab.servidos);
        printf("\tMaximo de coches: %d \n", cab.maxCoches);
        printf("\tCoches servidos: %d \n",cab.servidos);
        *t = *t + cab.totalEsperado;
    }else{
        printf("\tTiempo medio esperado: 0.00000\n");
        printf("\tMaximo de coches: %d \n", cab.maxCoches);
        printf("\tCoches servidos: %d \n",cab.servidos);
    }
}

