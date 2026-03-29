
/*
 * Modulo:exporta e importa modulo palabras
 * FICHERO:palabras.h
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#ifndef palabras
#define palabras

#include <stdio.h>
#include <stdbool.h>
#define MAX 35

typedef struct palabra{
    char letras [MAX];
    int longitud;
}palabra;

// Entrada:
// Requisitos:
// Salida: p, una palabra inicializada a 0 letras;
void prepararPalabra(palabra *p);



// Entrada: p, una palabra, el entero i y c un caracter
// Requisitos: i es menor o igual que la longitud de p
// Modifica: Cambia por c el caracter i-esimo de p;
void modificarCaracter(palabra p, int i, char c);

// Entrada: p, una palabra y el entero i
// Requisitos: i es menor o igual que la longitud de p
// Salida: Devuelve el caracter i-esimo de p;
char consultarCaracter(palabra p, int i);

// Entrada: p, una palabra;
// Requisitos:
// Salida: long, la longitud de p
int longitudPalabra(palabra p);

// Entrada: p, una palabra;
// Requisitos:
// Salida: el booleano b es verdadero si y solo si p no tiene letras
bool esPalabraVacia(palabra p);

// Entrada: p1 y p2, dos palabras;
// Requisitos:
// Salida: el booleano b es verdadero si y solo si p1 y p2 son iguales
bool sonPalabrasIguales(palabra p1, palabra p2);

// Entrada f: fichero de caracter, c caracter;
// Requisitos: El fichero no esta vacio y pd(f) = ↵M y ↵ 6 = ";
// Modifica: f avanzando el elemento distinguido hasta el principio de la siguiente palabra;
void saltarBlancos(FILE *f, char *c);

// Entrada f: fichero de caracter, c caracter, p palabra;
// Requisitos: El fichero no esta vacio y pd(f) = ↵M y ↵ 6 = ";
// Modifica: copia los caracteres leidos de un fichero f de una palabra a una p palabra;
// Salida: p contiene la primera palabra de;
void copiarLetras(FILE *f, char c, palabra *p);

// Entrada f: fichero de caracter;
// Requisitos: El fichero no esta vacio y pd(f) = ↵M y ↵ 6 = ";
// Modifica: f avanzando el elemento distinguido hasta el principio de la siguiente palabra;
// Salida: p (entero) contiene la primera palabra de ↵;
void leerPalabra(FILE *f, palabra *p);

#endif
