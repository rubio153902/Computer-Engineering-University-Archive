/*
 * PROGRAMA:Fichero de Primos de tipo 4n + 1
 * FICHERO:primos4n1.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
/*
 *  Macro:esTipo4n1
 *  Entrada: n numero primo
 *  Requisitos: Entrada n un numeroprime
 *  Salida: un booleano que dice si n es primo de tipo
 *  primo = 4n + 1
 */
#define esTipo4n1(n) (0 == (n-1) % 4)

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Obtiene los valores de un fichero primos.int
 *  REQUISITOS:los valores en el fichero han de ser primos
 *  SALIDA:El programa construye un fichero primos4n1.int con
 * los primos menores a 1008002 de la forma primo = 4n+1
 * siendo n un numero natural
 */
int main(void){

    char quiereSalir;
    FILE *fescribir, *fleer;
    int x;

    printf("\tPrograma: Fichero primos de tipo 4n+1\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (17/02/2024)\n\n");
    printf("El programa construye un fichero primos.int binario con los primos menores a 1008002 de la forma primo = 4n+1 siendo n un numero natural\n");

    do
    {
        if ((fleer=fopen("primos.int","rb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO de lectura\n");
            exit(-1);
        }
        if ((fescribir=fopen("primos4n1.int","wb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO de escritura\n");
            exit(-1);
        }
        while(!feof(fleer)){
            fread(&x, sizeof(int), 1, fleer);
            if (esTipo4n1(x)){
                printf("El numero %d es Primo de tipo 4n +1 y lo inserto en el fichero\n",x);
                fwrite(&x, sizeof(int), 1, fescribir);

            }
        }
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf(" %c", &quiereSalir);
        fclose(fleer);
        fclose(fescribir);
    } while (quiereSalir != 's');
}


