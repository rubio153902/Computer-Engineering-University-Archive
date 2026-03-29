/*
 * PROGRAMA:Apariciones de la primera palabra
 * FICHERO:cuenta2.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "palabras.h"

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Ninguna
 *  REQUISITOS:ninguno
 *  SALIDA: Dado un fichero de caracteres cu´entese el numero
 *  de veces que la primera palabra aparece a lo largo del
 *  mismo
 */
int main(void){

    char quiereSalir;
    int cont;
    palabra p, pInic;
    FILE *f;

    printf("\tPrograma: Apariciones de la primera palabra\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (19/03/2024)\n\n");
    printf("Dado un fichero de caracteres cuentese el numero de veces que la primera palabra aparece a lo largo del mismo\n");

    do
    {
        cont = 0;
        if ((f=fopen("ficheroPal.txt","r"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO\n");
            exit(-1);
        }
        leerPalabra(f, &pInic);
        while(!feof(f)){
            leerPalabra(f,&p);
            if (sonPalabrasIguales(pInic, p)){
                cont++;
            }


        }
        printf("\n\nHay un total de %d palabras iguales a la primera\n\n", cont);
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf("%c", &quiereSalir);
        fclose(f);
    } while (quiereSalir != 's');
    return 0;
}
