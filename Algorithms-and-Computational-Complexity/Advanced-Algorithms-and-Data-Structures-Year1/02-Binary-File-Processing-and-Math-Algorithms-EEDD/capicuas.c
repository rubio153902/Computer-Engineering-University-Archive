/*
 * PROGRAMA:Algoritmo Capicuas
 * FICHERO:capicuas.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
/*
 * Macro:esCapicua
 * Entrada: n, un numero entero
 * Requisitos: n >= 0
 * Salida: el booleano b sera verdadero si n era capicua
 */
#define esCapicua(n) (n == reverso(n))
#define N 1008002



/*
 * Funcion: Reverso
 * Entrada: el entero n = n1n2...nl,
 * Requisitos: n >= 0
 * Salida: m contiene los d´ıgitos de n invertidos (m = nl...n2n1)
 */
int reverso(int n);

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Ninguna
 *  REQUISITOS:ninguno
 *  SALIDA:El programa construye un fichero capicuas.int con
 * los capicuas menores a 1008002
 */
int main(void){

    char quiereSalir;
    int num;
    FILE *f;

    printf("\tPrograma: Fichero capicuas2\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (17/02/2024)\n\n");
    printf("El programa construye un fichero capicuas.int binario con los capicuas menores a 1008002\n");

    do
    {
        if ((f=fopen("capicuas.int","wb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO\n");
            exit(-1);
        }

        for(int i = 0; i < N ; i++){
            if (esCapicua(i)){
                printf("El numero %d es capicua y lo inserto en el fichero\n",i);
                fwrite(&i, sizeof(int), 1, f);

            }
        }
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf("%c", &quiereSalir);
        fclose(f);
    } while (quiereSalir != 's');
}

int reverso(int n)
{
    int m;
    m = 0;
    while (n>0)
    {
        m = 10*m + n%10;
        n = n/10;
    }
    return m;
}
