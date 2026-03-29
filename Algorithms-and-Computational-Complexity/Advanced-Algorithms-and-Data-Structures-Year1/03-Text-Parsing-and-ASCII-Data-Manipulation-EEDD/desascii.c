/*
 * Programa: desascii.c
 * Histórico:
 * Creado por Javier Rubio el 05/03/2024
 * version 1
 */

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


void leer_binario(FILE *f, int *bin);


int main (void){
    char quiereSalir, nombre [300], n;
    int bin ;
    FILE *f;
    printf("\tPrograma: desascii.c\n");
    printf("\tCreado por Javier Rubio el 28/03/2023\n");
    printf("\tconstruir la secuencia de elementos del codigo ASCII \n\tformada por los caracteres que corresponden a los codigos \n\tnumericos obtenidos al hacer dicha interpretacion del \n\tcontenido del fichero f \n");
    do{
        if ((f=fopen("binario.txt","r"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO\n");
            exit(-1);
        }
        leer_binario(f,&bin);
        while (!feof(f)){
            printf("Se ha leido %d \n", bin);
            leer_binario(f,&bin);

        }
        fclose(f);
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");;
        scanf("%c", &quiereSalir);
    }while (quiereSalir != 's');
    return 0;
}









void leer_binario(FILE *f, int *bin){
    char x;
    int i=0;
    *bin = 0;
    fread(&x, sizeof(char), 1, f);
    while ( i < 7 && !feof(f)){
        *bin = *bin * 2;
        if  (x == '1')
            *bin = *bin +1;
        fread(&x, sizeof(char), 1, f);
        i++;

    }
    *bin = *bin * 2;
    if  (x == '1')
        *bin = *bin +1;
}
