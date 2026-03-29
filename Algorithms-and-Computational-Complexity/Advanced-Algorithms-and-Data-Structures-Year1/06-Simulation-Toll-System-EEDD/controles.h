/*
    Modulo: controles.h
    Crado por: Javier Rubio
    Fecha: 10/05/2022s
    Descripcion:
        Este modulo tiene los controles para que el peaje funcione
        Version: 1.0.0
*/
#ifndef JR_CONTROLES_H
#define JR_CONTROLES_H
#include <stdio.h>
#include "peajes.h"
#include "reloj.h"

typedef struct frecuencia
{
    int tLlegada;
    int tMedio;
} Frecuencia;

typedef struct control
{
   Peaje peaje;
   Frecuencia trafico;
} Control;
/*
    Accion: iniciarControl
    Entrada: c de control
    Salida un c de control iniciado correctamente
*/
void iniciarControl (Control *c);
/*
    Accion: llega coche
    Entrada: un c de control y un r de reloj
    Salida: control c modificado si su instante coincide con eld e llegada
*/
void llegaCoche (Control *c, Reloj r);
/*
    Accion: marchacoche
    Entrada: un c de control y un r de reloj
    Salida: da informacion sobre diferentes datos de la cabina
*/
void marchaCoche (Control *c, Reloj r);

void mostrarResultados (Control c);

#endif // JR_CONTROLES_H


