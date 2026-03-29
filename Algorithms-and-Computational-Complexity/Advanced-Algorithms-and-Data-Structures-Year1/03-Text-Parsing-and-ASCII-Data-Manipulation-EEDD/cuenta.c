/*
 * PROGRAMA:Apariciones de la primera palabra
 * FICHERO:cuenta.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_MAX_CHAR 100
typedef struct{
    char letras[NUM_MAX_CHAR];
    int tam;
}palabra;



/*
 * accion: LeerPalabra(FILE *f, palabra pal)
 * Entrada: f; fichero de caracteres, pal; palabra
 * Requisitos: fichero abierto en lectura.
 */
void LeerPalabra(FILE *f, palabra *pal);
/*
 * funcion: sonPalabrasIguales(FILE *f, palabra pal)
 * Entrada: pal1; palabra, pal2; palabra
 * Requisitos: palabras inicializadas.
 */
bool sonPalabrasIguales(palabra pal1, palabra pal2);
/*
 * accion: LimpiaPal(palabra *p)
 * Entrada: p; palabra
 * Requisitos: palabra inicializada
 */
void LimpiaPal(palabra *p);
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
    int cont = 0;
    palabra p, pInic;
    FILE *f;

    printf("\tPrograma: Apariciones de la primera palabra\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (03/03/2024)\n\n");
    printf("Dado un fichero de caracteres cuentese el numero de veces que la primera palabra aparece a lo largo del mismo\n");

    do
    {
        if ((f=fopen("ficheroPal.txt","r"))==NULL) {
            printf("ERROR AL INTENTAR ABRIR EL FICHERO\n");
            exit(-1);
        }
        LeerPalabra(f, &pInic);
        while(!feof(f)){
            LeerPalabra(f,&p);
            if (sonPalabrasIguales(pInic, p)){
                cont++;
            }
            LimpiaPal(&p);

        }
        printf("Hay un total de %d palabras iguales a la primera\n", cont);
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf("%c", &quiereSalir);
        fclose(f);
    } while (quiereSalir != 's');
    return 0;
}
bool sonPalabrasIguales(palabra pal1, palabra pal2){
    int i = 0;

    if(pal1.tam != pal2.tam){
        return false;
    }
    else{
        while((i < pal1.tam) && (pal1.letras[i] == pal2.letras[i])){
            i++;
        }
        return (pal1.letras[i] == pal2.letras[i]);
    }

}
void LeerPalabra(FILE *f, palabra *pal){
    char c;
    (*pal).tam = 0;
    fread(&c, sizeof(char), 1, f);
    while(!feof(f) && c != ' '){
        (*pal).letras[(*pal).tam] = c;
        (*pal).tam++;
        fread(&c, sizeof(char), 1, f);
    }
    if(feof(f)){
        (*pal).letras[(*pal).tam - 1] = '\0';
        (*pal).tam--;
    }
}
void LimpiaPal(palabra *p){
    for(int i = 0 ; i < (*p).tam ; i++){
        (*p).letras[i] = '\0';
    }
    (*p).tam = 0;
}
