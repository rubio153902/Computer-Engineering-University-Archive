/*
 * PROGRAMA:Algoritmo Capicuas
 * FICHERO:capicuas1.c
 * HISTORICO:
 *      Creado por Javier Rubio Padilla
 *          version 1.0.0
 */

#include <stdio.h>
/*
 * Macro:esCapicua
 * Entrada: n, un numero entero
 * Requisitos: n >= 0
 * Salida: el booleano b sera verdadero si n era capicua
 */
#define esCapicua(n) (n == reverso(n))



/*
 * Funcion: Reverso
 * Entrada: el entero n = n1n2...nl,
 * Requisitos: n >= 0
 * Salida: m contiene los d´ıgitos de n invertidos (m = nl...n2n1)
 */
int reverso(int n);

/*
 *  PROGRAMA PRINCIPAL
 *  ENTRADA:por teclado un numero entre 0 y 100000
 *  REQUISITOS:ninguno
 *  SALIDA:El programa saca por pantalla
 *        si el numero es capicua o no lo es
 */
int main(void){

    char quiereSalir;
    int num;

    printf("\tPrograma: Algoritmo Vectores\n");
    printf("\tCreado por Javier Rubio Padilla\n");
    printf("\tVersion 1.0 (06/02/2024)\n\n");
    printf("El programa solicita al usuario un numero menor de 100.000 e indica si este\n");
    printf("es capicúa o no lo es\n\n");
    do
    {
        printf("Introduce un numero tal que 0<= numero <= 100000 : ");
        scanf(" %d",&num);
        while (0 > num || num > 100000)
        {
            printf("ERROR HAS INTRODUCIDO UN NUMERO NO VALIDO\n");
            printf("Introduce un numero tal que 0<= numero <= 100000: ");
            scanf(" %d",&num);
        }

        printf(" \n");
        if (esCapicua(num))
            printf("El numero introducido %d es capicua\n",num);
        else
            printf("El numero introducido %d no es capicua\n",num);
        printf("Si desea salir pulse s, para repetir la ejecucion cualquier otra cosa.\n");
        scanf("%c", &quiereSalir);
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
