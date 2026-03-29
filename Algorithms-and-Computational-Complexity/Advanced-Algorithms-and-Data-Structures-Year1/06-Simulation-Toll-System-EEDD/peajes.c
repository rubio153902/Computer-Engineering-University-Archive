/*
    Modulo: peajes.c
    Crado por: Javier Rubio
    Fecha: 06/05/2023
    Descripcion:
       Este modulo simula el funcionamiento de un peaje de autopista
        Version: 1.0.0
*/
#include "peajes.h"
#include "ruleta.h"
#include <stdio.h>
#define PROB_MAX 0.6
#define PROB_MEDIA 0.3
#define PROB_MIN 0.1

typedef struct pareja
{
    int can;
    int cab;
} Pareja;

typedef Pareja taux[NCAB];

typedef struct intervalo
{
    int min;
    int max;
} Intervalo;

Intervalo tipoCobro[] = {{15,30},{15,30},{15,45},{15,45},{30,60}};

/*
 * ACCIÓN:  intercambio
 * ENTRADA: t, de tipo taux; i, j, dos enteros
 * MODIFICA: t[i] = y, t[j] = x
 */

/*
 * ACCIÓN:  ordenar
 * ENTRADA: t, de tipo taux
 * REQUISITOS: NINGUNO
 * Salida: misma taux t pero ordenada
 */
void ordenar(taux  t){
    int i, j;
    Pareja aux;
    for(i = 0; i < NCAB-1; i++){
        for(j = i+1; j < NCAB; j++){
            if(t[j].can < t[i].can){
                aux = t[j];
                t[j] = t[i];
                t[i] = aux;
            }
        }
    }
}
/*
 * Accion: iniciarPeaje
 * Entrada: un peaje p
 * Salida: el mismo peaje p iniciado a 0
*/
void iniciarPeaje(Peaje *p)
{
    int i;
    for (i = 0; i < NCAB; i++)
        iniciarCab(&((*p)[i]),tipoCobro[i].min,tipoCobro[i].max);
}
/*
 * Accion: guargarcola
 * Entrada:un peaje p, un intcab entero y un r reloj
 * Salida: Encola un nuevo coche en una cabina
*/
void guardaCola(Peaje p, int ncab, Reloj r)
{
    encolarCoche(&(p[ncab]),r);
}
/*
 * Accion: encolarCoche
 * Entrada:un p de peaje
 * Salida: Elige una cabina entre las tres menos ocupadas
*/
int eligeCabina(Peaje p)
{
    taux t;
    int n,x, i;
    for(i = 0; i < NCAB; i++){
        t[i].can = cuantosCoches(p[i]);
        t[i].cab = i;
    }
    ordenar(t);
    x = eleccionCon3Probabilidades(PROB_MAX,PROB_MEDIA,PROB_MIN);
    n = t[x].cab;
    return n;
}
/*
 * Accion: rondaCabinas
 * Entrada:un p de peaje y un r de reloj
 * Salida: Simula una ronda de servicio de las cabina
*/
void rondaCabinas(Peaje *p, Reloj r)
{
    for(int i=0;i<NCAB;i++){
        servCabina(&((*p)[i]),r);
    }
}


void mostrarPeaje(Peaje p)
{
    float t;
    int coches = 0;
    for(int i = 0; i < NCAB; i++){
        printf("Cabina %d : \n",i+1);
        mostrarCabina(p[i],&t);
        coches = coches + p[i].servidos;
    }printf("\nTotal del peaje: \n");
    if(coches==0){
        printf("\tEl tiempo medio de espera en el peaje es: %d\n",coches);
    }else
        printf("\tEl tiempo medio de espera en el peaje es: %f\n",t/coches);
    printf("\tTotal de coches servidos: %d\n",coches);
}
