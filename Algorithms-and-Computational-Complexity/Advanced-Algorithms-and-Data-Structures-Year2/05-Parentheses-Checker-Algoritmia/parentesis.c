
#include<stdio.h>
#include <string.h>
#include "pilaEnterosDinamica.h"
#define TAM 10

int main(){
    int i;
	tipoElementoPila elem;
	tipoPila pila;
	char frase[TAM] = "(8{9o)}9)";
    bool anidados;
    anidados = true;
	nuevaPila(&pila);
    printf ("El recorrido ha empezado\n");
    for (i = 0; i<TAM;i++){
        printf ("%d\n", i);
        if (frase[i] == '{'||frase[i] == '('){
            printf ("El elemento a apilar es: %c\n", frase[i]);
            apilar (&(pila), frase[i]);
            printf ("La cima es: %c\n", frase[i]);
        }
        else if (frase[i] == '}'||frase[i] ==')'){
            elem = cima(pila);
            printf ("La cima es: %c\n", elem);
            printf ("El elemento a comparar es %c\n", frase [i]);
            if (!esNulaPila (pila) && ((frase[i] == '}' && elem == '{')||((frase[i] == ')' && elem == '(')))){
                printf ("Se va a desapilar: %c\n", elem);
                desapilar (&pila);
                elem = cima(pila);
                printf ("La nueva cima es: %c\n", elem);
            }
            else{
                anidados = false;
                printf ("Los parentesis NO estan bien colocados\n");
                break;
            }
        }
    }
    if (anidados){
        printf ("Los parentesis SI estan bien colocados\n");
    }
}
