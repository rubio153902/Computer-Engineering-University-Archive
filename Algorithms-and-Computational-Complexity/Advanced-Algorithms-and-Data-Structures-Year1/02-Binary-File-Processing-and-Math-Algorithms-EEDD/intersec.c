/*
 * PROGRAMA:Interseccion ordenada
 * FICHERO:intersec.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Obtiene tres ficheros binaros de enteros
 *  REQUISITOS:los valores de los ficheros han de estar
 *      ordenados de manera creciente estrictamente f1 y f2 al
 *      menos un elemento.
 *  SALIDA:El programa construye un fichero con
 *      los valores de la interseccion de los dos primeros
 */
int main(int argc, char *argv[]){
    // ./intersec "F1" "F2" "FD"

    char quiereSalir;
    FILE *f1, *f2, *fd;
    int x, y;

    printf("\tPrograma: Interseccion ordenada\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (17/02/2024)\n\n");
    printf("El programa construye un fichero interseccion de otros dos dados\n");

    do
    {
        if ((f1=fopen(argv[1],"rb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO de lectura 1\n");
            exit(-1);
        }
        if ((f2=fopen(argv[2],"rb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO de lectura 2\n");
            exit(-1);
        }
        if ((fd=fopen(argv[3],"wb"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO de escritura\n");
            exit(-1);
        }
        fread(&x, sizeof(int), 1, f1);
        fread(&y, sizeof(int), 1, f2);
        while(!feof(f1) && !feof(f2)){
            /*printf("He leido el numero %d del fichero %s\n", x, argv[1]);
            printf("He leido el numero %d del fichero %s\n\n", y, argv[2]);*/
            if (x<y){
                fread(&x, sizeof(int), 1, f1);
            }
            else if(x>y){
                fread(&y, sizeof(int), 1, f2);
            }
            else{
                printf("El numero %d esta en ambos ficheros\n", x);
                fwrite(&x, sizeof(int), 1, fd);
                fread(&x, sizeof(int), 1, f1);
                fread(&y, sizeof(int), 1, f2);
            }
        }

        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf(" %c", &quiereSalir);
        fclose(f1);
        fclose(f2);
        fclose(fd);
    } while (quiereSalir != 's');
}


