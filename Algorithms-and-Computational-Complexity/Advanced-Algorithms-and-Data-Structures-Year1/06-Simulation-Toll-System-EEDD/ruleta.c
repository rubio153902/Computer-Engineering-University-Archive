/*
    Modulo: ruleta.c
    Crado por: Javier Rubio
    Fecha: 29/04/2024
    Descripcion:
        Este modulo contiene una serie de operaciones que permiten generar numeros
        aleatorios de acuerdo a distintas distribuciones y probabilidades.

        Version: 1.0.0
*/

#include "ruleta.h"

/*
    Funcion: iniciarRuleta
    Salida: Devuelve la ruleta iniciada, iniciando la generacion de numeros aleatorios
*/
void iniciarRuleta()
{
    srand(time(NULL));
}
/*
    Funcion: distribucionExponencial
    Entrada: entero media
    Salida: implementa una distribucion exponencial de media tmedio en el entero t
*/
int distribucionExponencial(int media){
    float z, x;
    int t;
    z = RAND_MAX;
    x = rand()/z;
    t = (-log(1-x)*media);
    while(t==0){
        x = rand()/z;
        t = (-log(1-x)*media);
    }return t;
}
/*
    Funcion: distribucionLineal
    Entrada: min y max de tipo entero
    Salida: implementa una distribucion lineal entre min y max en el entero t
*/

int distribucionLineal(int max, int min)
{
    float z, x;
    int t;
    z = RAND_MAX;
    x = rand()/z;
    t = ((max-min)*x)+min;
    return t;
}
/*
    Funcion: eleccionCon3Probabilidades
    Entrada: maxp, medp y minp de real
    Salida: elige entre tres opciones con prob. dadas en el entero n
*/
int eleccionCon3Probabilidades(float maxp,float medp,float minp)
{
    float z, x, elec[3];
    int n;
    z = RAND_MAX;
    elec[0] = maxp;
    elec[1] = medp + maxp;
    elec[2] = 1;
    x = rand()/z;
    n = 0;
    while((elec[n] < x) && (n < 2))
        n = n + 1;
    return n;
}

