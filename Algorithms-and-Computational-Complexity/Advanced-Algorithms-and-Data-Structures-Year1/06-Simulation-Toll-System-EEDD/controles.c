/*
    Modulo: controles.c
    Crado por: Javier Rubio
    Fecha: 10/05/2024
    Descripcion:
        Este modulo tiene las acciones y funciones para que el peaje funcione
        Version: 1.0.0
*/

#include "controles.h"
#include "cabinas.h"
#include "ruleta.h"
#include <stdio.h>

/*
    Accion: iniciarControl
    Entrada: c de control
    Salida un c de control iniciado correctamente
*/
void iniciarControl (Control *c)
{
    printf("Dame el tiempo medio entre llegadas (en segundos):\n");
    scanf("%d", &(c -> trafico.tMedio));
    c -> trafico.tLlegada = distribucionExponencial(c -> trafico.tMedio);
    iniciarPeaje(&(c->peaje));
}
/*
    Accion: llega coche
    Entrada: un c de control y un r de reloj
    Salida: control c modificado si su instante coincide con eld e llegada
*/
void llegaCoche (Control *c, Reloj r)
{
    int n;
    if (instante(r) == c->trafico.tLlegada)
    {
        n = eligeCabina(c->peaje);
        guardaCola(c -> peaje, n, r);
        c->trafico.tLlegada = instante(r) + distribucionExponencial(c->trafico.tMedio);
    }
}
/*
    Accion: marchacoche
    Entrada: un c de control y un r de reloj
    Salida: da informacion sobre diferentes datos de la cabina
*/
void marchaCoche(Control* c, Reloj r)
{
    rondaCabinas (&c -> peaje, r);
}


void mostrarResultados(Control c)
{
    mostrarPeaje (c.peaje);
}



