/*
 * PROGRAMA:Suma de matrices cuadradas 3x3
 * FICHERO:sumMat.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */
#include <stdio.h>
#include <stdlib.h>
#define N 3
typedef float matriz [N][N];

 /*
 *  Funcion:leerMat
 *  Entrada: por teclado una matriz 3x3 de valores reales y una matriz 3x3 que sera modificada
 *  Requisitos: ninguno
 *  Modifica:modifica la matriz m añadiendole los valores dados por teclado
*/
void leerMat(matriz m);

 /*
 *  Funcion:ImprimeMat
 *  Entrada:una matriz m 3x3 de valores reales
 *  Requisitos:m inicializada
 *  Salida:Muestra por pantalla la matriz m.
*/
void ImprimeMat(matriz m);

 /*
 *  Funcion:sumaMatrices
 *  Entrada:tres matrices m1, m2, sumaMatriz 3x3 de valores reales
 *  Requisitos:m1 y m2 han de estar inicializadas
 *  Modifica:sumaMatriz se modificara tal que sumaMatriz[i][j] = m1[i][j] + m2[i][j]
*/
void sumaMatrices(matriz m1, matriz m2, matriz sumaMatriz);

 /*
 *  Funcion:matrizTraspuesta
 *  Entrada:Una matriz m 3x3 de valores reales
 *  Requisitos:matriz m inicializada
 *  Modifica:modifica m tal que m[i][j] = m[j][i]
*/
void matrizTraspuesta(matriz m);

/*
 *  Funcion:intercambio
 *  Entrada: a = A, b = B dos valores reales
 *  Requisitos: ninguno
 *  Modifica: las variables a y b pasan a valer a = B y b = A
*/
void intercambio(float *a, float *b);

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:Nada
 *  REQUISITOS:ninguno
 *  SALIDA:El programa saca por pantalla la suma de las matrices, las matrices traspuestas y la suma de ambas sumas
 *
 */
int main(void){


    matriz m1, m2, sumaMatriz, sumaTraspuesta, sumaTotal;
    char quiereSalir;

    printf("\tPrograma: Algoritmo Vectores\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (06/02/2024)\n\n");
    printf("El programa saca por pantalla:\n la suma de las matrices, las matrices traspuestas y la suma de ambas sumas\n");
    do
    {
        leerMat(m1);
        printf("\n");
        leerMat(m2);

        printf("La suma de las matrices matriz1 y matriz2 es:\n");
        sumaMatrices(m1, m2, sumaMatriz);
        ImprimeMat(sumaMatriz);

        matrizTraspuesta(m1);
        matrizTraspuesta(m2);
        printf("La suma de las traspuestas de las matrices matriz1 y matriz2 es:\n");
        sumaMatrices(m1, m2, sumaTraspuesta);
        ImprimeMat(sumaTraspuesta);

        printf("La suma de las matrices matriz2 y matriz2 y sus respectivas traspuestas es:\n");
        sumaMatrices(sumaMatriz, sumaTraspuesta, sumaTotal);
        ImprimeMat(sumaTotal);

        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa. ");
        scanf("\n%c", &quiereSalir);
    } while (quiereSalir != 's');
}

void leerMat(matriz m){
    int i,j;
    printf("Introduce los valores para la matriz: \n");
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            printf("Da un valor para m[%d][%d]:\n",i, j);
            scanf("%f", &m[i][j]);
        }
    }
}

void ImprimeMat(matriz m){
    int i,j;
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            printf("%.2f ",m[i][j]);
        }
        printf("\n");
    }
    printf("\n\n");
}

void sumaMatrices(matriz m1, matriz m2, matriz sumaMatriz){
    int i,j;
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            sumaMatriz[i][j] = m1[i][j] + m2[i][j];
        }
    }
}

void matrizTraspuesta(matriz m){
    int i,j;
    for(i = 0; i < N-1; i++){
        for(j = i+1; j < N; j++){
            intercambio(&m[i][j], &m[j][i]);
        }
    }
}
void intercambio(float *a, float *b){
    float aux;
    aux = *a;
    *a = *b;
    *b = aux;
}
