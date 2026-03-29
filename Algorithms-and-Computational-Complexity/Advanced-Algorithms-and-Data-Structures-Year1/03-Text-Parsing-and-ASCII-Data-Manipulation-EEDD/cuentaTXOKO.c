
/*
 * Nombre: Iñaki Ozcariz
 * Programa: cuenta.c
 * Fecha: 09/03/2022
*/
#include <stdio.h>
#define M 50
typedef struct palabra{
    char letras [M];
    int longitud;
}Palabra;
typedef enum {FALSE = 0, TRUE = 1} boolean;
/*
 * Entrada: f un fichero de caracter;
 * Requisitos: pd(f) = aM con a != E "
 * Modifica: f, a la salida el elemento distinguido de f  * es el primer caracter no blanco de a
 * Salida: c, un caracter que coincide con el elemento distinguido de f
*/
void saltar_blancos (FILE * f, char *c);
/*
 * Entrada f fichero de caracter no vacio y c caracter
 * Requisitos: c coincide con el elemento distinguido de  * f
 * Modifica: f avanzando el elemento distinguido hasta  * el principio de la siguiente palabra
 * Salida: pi (entero) contiene la primera palabra del 
 * fichero f
 */
void copiar_letras(FILE * f, char *c, Palabra *p);
/*
 * Entrada: f fichero de caracteres.
 * Modifica:
 * Salida: pi primera palabra del fichero f
*/
void iniciar_primera_palabra (FILE * f, Palabra *p);
/*
 * Entrada: f fichero de caracteres.
 * Modifica:
 * Salida: p conjunto de caracteres precedidos por un caracter en blanco
*/
void leer_palabra (FILE * f, Palabra *p);
/*
 * Entrada: pi y p palabras del fichero f
 * Modifica:
 * Salida: b booleano que indica si ambas palabras son iguales
*/
boolean sonPalabrasIguales (Palabra p1, Palabra p2);
/*void preparar_palabra (Palabra *p);*/
int main (void)
{
    printf("Nombre: Iñaki Ozcariz\n");
    printf("Programa: cuenta.c\n");
    printf("Fecha: 04/03/2022\n");
    printf("Descripcion: Este programa cuenta el numero de veces que \n");
    printf("la  primera palabra aparece a lo largo del mismo. \n");
    char quiereSalir, nombre [300];
    Palabra pi, p;
    int cont;
    FILE * f;
    do
    {
        printf("Introduzca el nombre del fichero a tratar\n");
        scanf("%s", nombre);
        f = fopen(nombre, "w");
        fputs("la lo le la lo le la perro la la perro", f);
        fclose (f);
        f = fopen(nombre, "r");
        cont = 1;
        iniciar_primera_palabra (f, &pi);
        while (!feof (f))
        {
            leer_palabra (f, &p);
            if (sonPalabrasIguales (pi, p))
                cont = cont + 1;
        }
        printf ("El numero de palabras iguales a la primera es de: %d \n", cont);
        fclose (f);
        printf("Si desea salir pulse s, para repetir la ejecucion pulse\n");
        printf("cualquier otra cosa.");
        scanf("\n%c", &quiereSalir);
    }while (quiereSalir != 's');
    return 0;
}
void saltar_blancos(FILE * f, char *c)
{
    *c = fgetc(f);
    while (!feof(f) && *c == ' ')
    {
        *c = fgetc(f);
    }
}
void copiar_letras(FILE * f, char *c, Palabra *p)
{
    p -> longitud = 0;
    while (!feof (f) && *c != ' ')
    {
        p->letras [p->longitud] = *c;
        p->longitud = p->longitud + 1;
        *c = fgetc (f);
    }
    if (*c != ' ')
    {
       p->letras [p->longitud] = *c;
       p->longitud = p->longitud + 1;
    }
}
void iniciar_primera_palabra (FILE * f, Palabra *p)
{
    char c;
    saltar_blancos (f, &c);;
    copiar_letras (f, &c, p);
}
void leer_palabra (FILE * f, Palabra *p)
{
    char c;
    saltar_blancos (f, &c);
    copiar_letras (f, &c, p);
}
boolean sonPalabrasIguales (Palabra p1, Palabra p2)
{
    boolean b;
    int i;
    if (p1.longitud == p2.longitud)
    {
        printf ("SI ha entrado en el buque de posibles palabras iguales\n");
        printf ("Longitudes: %d y %d \n", p1.longitud, p2.longitud);
        printf ("\n");
        i = 0;
        while ((i < p1.longitud - 1) && (p1.letras[i] == p2.letras[i]))
        {
            printf (" %c, %c \n", p1.letras [i], p2.letras [i]);
            i = i + 1;
        }
        b = (p1.letras[i] == p2.letras[i]);
    }
    else
    {
        b = 0;
        printf ("NO ha entrado en el buque de posibles palabras iguales\n");
        printf ("\n");
    }
    return b;
}
/*void preparar_palabra (Palabra *p)
{
    p.longitud = 0;
}*/
