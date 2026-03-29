/*
    Modulo: peajes.h
    Crado por: Javier Rubio
    Fecha: 06/05/2023
    Descripcion:
        Este modulo simula el funcionamiento de un peaje de autopista
        Version: 1.0.0
*/
#ifndef JR_PEAJES_H
#define JR_PEAJES_H
#define NCAB 5 //numero de cabinas
#include <stdio.h>
#include "reloj.h"
#include "cabinas.h"

typedef Cabina Peaje[NCAB];


/*
 * Accion: iniciarPeaje
 * Entrada: un peaje p
 * Salida: el mismo peaje p iniciado a 0
*/
void iniciarPeaje(Peaje * p);
/*
 * Accion: contarCoche
 * Entrada:un peaje p, un intcab entero y un r reloj
 * Salida: Encola un nuevo coche en una cabina
*/
void guardaCola(Peaje p, int ncab, Reloj r);
/*
 * Accion: encolarCoche
 * Entrada:un p de peaje
 * Salida: Elige una cabina entre las tres menos ocupadas
*/
int eligeCabina(Peaje p);
/*
 * Accion: rondaCabinas
 * Entrada:un p de peaje y un r de reloj
 * Salida: Simula una ronda de servicio de las cabina
*/
void rondaCabinas(Peaje *p, Reloj r);
void mostrarPeaje (Peaje p);
#endif //JR_PEAJES_H
