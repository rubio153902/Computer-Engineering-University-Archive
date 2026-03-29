/*
 * PROGRAMA:calculadora
 * FICHERO:calculadora.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdbool.h>
#include "pilaDeEnteros.h"//en mi aulario
#include "operadores.h"//en mi aulario
#include "simbolos.h"//en mi aulario
#include "pilaDeSimbolos.h"
#include "expresion.h"
#include "evaluador.h"
#include "conversor.h"
#include <string.h>

#define MAX 100

int main(void){
    char quiereSalir, cadena[MAX];
    int sol;
    Expresion expresion;

    printf("\tPrograma: calculadora\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (14/03/2024)\n\n");
    printf("Calcula una expresion bien escrita dada\n");
    do
    {
        printf ("Introduce una expresion: ");
        scanf ("%s", cadena);
        printf ("%s\n", cadena);
        transformaPolonesa(cadena, &expresion);

        sol = evaluaPolonesa(expresion);
        printf ("El resultado de la expresion es: %d\n", sol);

        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf(" %c", &quiereSalir);
    } while (quiereSalir != 's');
    return 0;
}
