/*
    Modulo: cabina.h
    Crado por: Javier Rubio
    Fecha: 06/05/2024
    Descripcion:
        Este modulo simula el funciomaiento de cada una de las cabinas
        Version: 1.0.0
*/
#ifndef JR_CABINAS_H
#define JR_CABINAS_H
#include <stdio.h>
#include "colaDeEnteros.h"
#include "reloj.h"
typedef struct cabina
{
    int nCoches;
    int maxCoches;
    int servidos;
    int totalEsperado;
    int proxServ;
    int minServ;
    int maxServ;
    ColaDeEnteros colaCoches;
} Cabina;
/*
 * Accion: iniciarCab
 * Entrada: cabina cab y dos enteros min serv y maxserv
 * Salida: pone a 0 los calores de la cabina e incluye el minserv y el maxserv dado
*/
void iniciarCab(Cabina * cab, int tmin, int tmax);
/*
 * Accion: contarCoche
 * Entrada:cabina cab y un reloj r
 * Salida: se encarga de contar un coche si este ha llegado a la cabina
*/
void contarCoche(Cabina * cab, Reloj r);
/*
 * Accion: encolarCoche
 * Entrada:cabina cab y un reloj r
 * Salida: añade un coche a la cola de enteros de la cabina
*/
void encolarCoche(Cabina * cab, Reloj r);
/*
 * Funcion: cuantosCoches
 * Entrada: un cabina cab
 * Salida: un entero que indica el numero de coches de la cabina
*/
int cuantosCoches(Cabina cab);
/*
 * Accion: servCabina
 * Entrada:cabina cab y un reloj r
 * Salida: hace avanzar los coche de la cola de enteros de la cabina
*/
void servCabina(Cabina *cab,Reloj r);
void mostrarCabina(Cabina cab,float *t);
#endif // JR_CABINAS_H
