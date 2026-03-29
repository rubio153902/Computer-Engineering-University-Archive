/*
 *  Programa: simPeaje
 *  Fichero: simPeaje.c
 * Creado por Javier Rubio
 */
#include <stdio.h>
#include "controles.h"
#include "reloj.h"
#include "peajes.h"
#include "ruleta.h"
#include "cabinas.h"


#define TSIM 10800

void iniciarSimulacion(Control *c);

void siguienteIteracion(Control* c, Reloj r);

void mostrarResultados(Control c);

int main()
{
  Reloj r;
  Control c;
  char quiereSalir;
  printf("Programa: simPeaje\n");
  printf("Autor: Javier Rubio Padilla\n");
  printf("Realizado el: 30/04/2024\n");
  printf("Este programa simula el funcionamiento del peaje durante 3 horas y obtiene el tiempo medio\n");
  printf("de espera y longitud máxima de la cola en cada una de las cabinas, el tiempo medio de\n");
  printf("espera en el peaje y el número total de coches servidos.\n");
  do
  {
        aCero(&r);
        iniciarSimulacion(&c);
        while(instante(r) != TSIM)
        {
            tic(&r);
            siguienteIteracion(&c, r);
        }
        mostrarResultados(c);
        printf("\n Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa: ");
        scanf("\n%c", &quiereSalir);
    }while (quiereSalir != 's');
  return 0;
}
/*
 * ACCIÓN:  iniciarSimulacion
 * ENTRADA: NADA
 * REQUISITOS: la simulación no ha sido inicializada todavía
 * SALIDA:  El control c pasa ha estar inicializado y se fija la semilla aleatoria
 */
void iniciarSimulacion(Control *c)
{
    iniciarRuleta();
    iniciarControl(c);
}
/*
 * ACCIÓN:  siguienteIteracion
 * ENTRADA: reloj r
 * REQUISITOS: la simulación ha sido inicializada
 * MODIFICA:  El control c, llegan coches al control y otros se marchan
 */
void siguienteIteracion(Control* c, Reloj r) {
    llegaCoche(c, r);
    marchaCoche(c, r);
}

