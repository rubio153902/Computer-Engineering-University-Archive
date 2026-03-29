#include<stdio.h>

#include "secuenciaEnteros.h"


void nuevaSecuencia(tipoSecuencia* s){
    nuevaPila(&s->pilaIzq);
    nuevaPila(&s->pilaDcha);
}

void insertarDelantePunto(tipoSecuencia* s, tipoElementoPila elem){
    apilar (&(s->pilaIzq) , elem);

}

void insertarEnPunto(tipoSecuencia* s, tipoElementoPila elem){
    apilar (&(s->pilaDcha) , elem);

}

void eliminarEnPunto(tipoSecuencia*s){
    desapilar (&(s->pilaDcha));
}

tipoElementoPila consultarEnPunto(tipoSecuencia s){
    return cima(s.pilaDcha);
}

void avanzarPunto (tipoSecuencia* s){
    desapilar (&(s->pilaIzq));
}

void moverPuntoAlPrincipio (tipoSecuencia*s){
    while (!esNulaPila(s->pilaIzq)){
        tipoElementoPila e;
        e = cima (s->pilaIzq);
        desapilar (&(s->pilaIzq));
        apilar (&(s->pilaDcha), e);
    }
}

bool esPuntoUltimo(tipoSecuencia s){
    return esNulaPila(s.pilaDcha);
}

bool esVaciaSecuencia(tipoSecuencia s){
    return esNulaPila(s.pilaDcha) && esNulaPila(s.pilaIzq);
}
