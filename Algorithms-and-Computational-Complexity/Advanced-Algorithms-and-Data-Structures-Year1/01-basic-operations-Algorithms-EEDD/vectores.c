/*
 * PROGRAMA:Algoritmo Vectores
 * FICHERO:vectores.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
#include <stdlib.h>
#define N 10
typedef float vector [N];

/*
 *  Funcion:producto_escalar
 *  Entrada: v1 y v2, dos vectores de N reales con valores v1i = Ai y v2i = Bi
 *  Requisitos: Ninguno
 *  Salida: un real prod = Σ1≤i≤N Ai * Bi
 */
float producto_escalar(vector, vector);

/*
 *  Funcion:intercambio
 *  Entrada: a = A, b = B dos valores reales
 *  Requisitos: ninguno
 *  Modifica: las variables a y b pasan a valer a = B y b = A
*/
void intercambio(float *, float *);

/*
 *  Funcion: posicionMaximoEnPrefijo
 *  Entrada: a un vector de N reales con valores ai = Ai y m = M un entero
 *  Requisitos: 0 < M ≤ N
 *  Salida: el entero pos verificando que pos = I significa que ∀k ≤ M se verifica aI ≥ ak
 */
int posicionMaximoEnPrefijo(vector, int );

/*
 *  Funcion:OrdenaVector
 *  Entrada: a un vector de N reales con valores ai = Ai
 *  Requisitos: Ninguno
 *  Modifica: a contiene todos los valores iniciales pero ordenados de menor a mayor
*/
void OrdenaVector(vector);

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:por teclado un vector de 10 valores reales
 *  REQUISITOS:ninguno
 *  SALIDA:El programa saca por pantalla el producto escalar de un vector introducido por pantalla
 *        y el del mismo vector ordenado de menor a mayor
 */
int main(void){
    float prodescal1, prodescal2, diferencia;
    vector v1,v2;
    char quiereSalir;
    printf("\tPrograma: Algoritmo Vectores\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (06/02/2024)\n\n");
    printf("El programa saca por pantalla el producto escalar de un vector introducido por pantalla\n");
    printf(" y el del mismo vector ordenado de menor a mayor\n");
    do
    {
        for(int i = 0; i < N ; i++ ){
            printf("Escribe el valor real para v1[%d]: \n", i);
            scanf("%f", &v1[i]);
            v2[i] = v1[i];
        }

        prodescal1 = producto_escalar(v1, v1);
        printf("El producto escalar de v1 y v1 es: %f\n", prodescal1);
        OrdenaVector(v1);

        prodescal2 = producto_escalar(v1, v2);
        printf("El producto escalar de v1 y v2 es: %f\n", prodescal2);
        diferencia = prodescal1 - prodescal2;
        printf("La diferencia en valor absoluto de los productos escalares es de: %f \n", (float)abs(diferencia));
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa. ");
        scanf("\n%c", &quiereSalir);
    } while (quiereSalir != 's');
}

float producto_escalar(float v1[],float v2[]){

    float productoEscalar = 0;
    for(int i = 0; i<N ; i++ ){
        productoEscalar += v1[i]*v2[i];
    }
    return productoEscalar;
}
void OrdenaVector(vector v){
    int MaxPrefijo;
    for(int i = 1 ; i < N; i++ ){
        MaxPrefijo = posicionMaximoEnPrefijo(v, N-i);
        intercambio(&v[N-i],&v[MaxPrefijo]);
    }
}
void intercambio(float *a, float *b){
    float aux;
    aux = *a;
    *a = *b;
    *b = aux;
}

int posicionMaximoEnPrefijo(vector v, int M){
    int pos = 0;
    for(int i = 0; i<=M ; i++){
        if(v[i] > v[pos]){
            pos = i;
        }
    }
    return pos;
}

