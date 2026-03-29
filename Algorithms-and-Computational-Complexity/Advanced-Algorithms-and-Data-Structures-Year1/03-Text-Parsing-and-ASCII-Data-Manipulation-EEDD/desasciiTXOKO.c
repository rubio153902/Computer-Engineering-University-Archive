/*
 * Programa: desascii.c
 * Histórico:
 * Creado por Iñaki Ozcáriz el 28/03/2023
 * version 1
 */

#include <stdio.h>
#include <stdbool.h>


void leer_binario(FILE *f, int *bin);


int main (void){
    char res, nombre [300], n;
    int bin ;
    FILE *f;
    FILE *g;
    printf("\tPrograma: desascii.c\n");
    printf("\tCreado por Iñaki Ozcáriz el 28/03/2023\n");
    printf("\t(DECRIPCION DE QUE HA HACE EL PROGRAMA)\n");
    do{
        printf("Por favor, introduce el nombre del fichero a tratar: \n");
        scanf("%s", nombre);
        f = fopen(nombre, "w");
        fputs("0110110101100001011100100110100101101111001000000110010101110011001000000110110101100001011100110010000001100111011000010111100100100000 011100010111010101100101001000000111001001100001011001100110000100001010", f);
        fclose(f);
        f = fopen(nombre, "r");
        g = fopen("ascii", "w");
        bin = 0;
        while (!feof(f)){
            leer_binario(f,&bin);
            fputc(bin,g);

        }
        fclose(f);
        fclose(g);
        g = fopen("ascii", "r");
        n = fgetc(g);
        printf("La palabra que contiene el fichero es: ");
        while(!feof(g)){
            printf("%c", n);
            n = fgetc(g);

        }


        printf("\nSi desea continuar ejecutando el programa pulse s/S\n");
        printf("sino cualquier otra cosa:");
        scanf("%c\n", &res);
    }while (res == 's' || res == 'S');
}









void leer_binario(FILE *f, int *bin){
    char x;
    for (int i=0; i < 8; i=i+1){
        x = fgetc(f);
        *bin = *bin * 2;
        if  (x == '1')
            *bin = *bin +1;


    }
}
