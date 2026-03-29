/*
 * PROGRAMA:Fichero de Primos
 * FICHERO:primos.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 1008002



/*
 * Funcion: esPrimo
 * Entrada: el entero n,
 * Requisitos: n > 1
 * Salida: bool que dice si un numero es primo o no.
 */
bool esPrimo(int n);

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Ninguna
 *  REQUISITOS:ninguno
 *  SALIDA:El programa construye un fichero primos.int con
 * los primos menores a 1008002
 */
int main(void){

    char quiereSalir;
    FILE *f;
    int i;

    printf("\tPrograma: Fichero primos\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (17/02/2024)\n\n");
    printf("El programa construye un fichero primos.int binario con los primos menores a 1008002\n");

    do
    {
        if ((f=fopen("primos.int","wb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO\n");
            exit(-1);
        }
        i = 2;
        printf("El numero %d es Primo y lo inserto en el fichero\n",i);
        fwrite(&i, sizeof(int), 1, f);
        for(i = 3; i < N ; i+=2){
            if (esPrimo(i)){
                printf("El numero %d es Primo y lo inserto en el fichero\n",i);
                fwrite(&i, sizeof(int), 1, f);

            }
        }
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf(" %c", &quiereSalir);
        fclose(f);
    } while (quiereSalir != 's');
}

bool esPrimo(int n)
{
    int k;
    bool b;
    if(n == 2)
        return true;
    else if(n == 3)
        return true;
    else{
        if(n % 2 == 0)
            return false;
        else{
            k = 3;
            while ((n > k * k) && (n % k != 0))
                k += 2;
            b = n % k != 0;
        }
    }
    return b;
}
