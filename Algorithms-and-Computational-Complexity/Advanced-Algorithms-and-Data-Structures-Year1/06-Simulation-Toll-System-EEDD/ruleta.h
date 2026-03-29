/*
    Modulo: ruleta.h
    Crado por: Javier Rubio
    Fecha: 29/04/2024
    Descripcion:
        Este modulo contiene una serie de operaciones que permiten generar numeros
        aleatorios de acuerdo a distintas distribuciones y probabilidades.

        Version: 1.0.0
*/
#ifndef JR_RULETA_H
#define JR_RULETA_H
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>
/*
    Funcion: iniciarRuleta
    Salida: Devuelve la ruleta iniciada, iniciando la generacion de numeros aleatorios
*/
void iniciarRuleta();
/*
    Funcion: distribucionExponencial
    Entrada: entero media
    Salida: implementa una distribucion exponencial de media tmedio en el entero t
*/
int distribucionExponencial(int media);
/*
    Funcion: distribucionLineal
    Entrada: min y max de tipo entero
    Salida: implementa una distribucion lineal entre min y max en el entero t
*/
// implementa una distribucion lineal entre min y max
int distribucionLineal(int min, int max);
/*
    Funcion: eleccionCon3Probabilidades
    Entrada: maxp, medp y minp de real
    Salida: elige entre tres opciones con prob. dadas en el entero n
*/
int eleccionCon3Probabilidades(float maxp,float medp,float minp);
#endif //JR_RULETA_H
