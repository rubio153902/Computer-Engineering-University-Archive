#include "maxMonticulo.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


void nuevoMaxMonticulo(tipoMaxMonticulo* m, int e){
    m->pos = -1;
    m->numEl = e;
    m->array = (tipoElementoMaxMonticulo*)malloc(e*sizeof(tipoElementoMaxMonticulo));
}

bool esVacio(tipoMaxMonticulo m){
    return(m.pos == -1);
}

bool estaLleno(tipoMaxMonticulo m){
    return (m.pos == m.numEl);
}

void mostrarAnchura(tipoMaxMonticulo m){
    for(int i = 0; i <= m.pos; i++){
        printf("%d ", m.array[i]);
    }
}

tipoElementoMaxMonticulo devolverRaiz(tipoMaxMonticulo m){
    return (m.array[0]);
}

void insertarMaxMonticulo(tipoMaxMonticulo *m, tipoElementoMaxMonticulo e){
    if(estaLleno(*m)){
        printf("Error insertar en maxMonticulo lleno\n");
    }
    else{
        int aux, pos;
        m->pos++;
        pos = m->pos;
        m->array[pos] = e;

        while(m->array[pos] > m->array[(pos-1)/2] && pos > 0){

            aux = m->array[pos];
            m->array[pos] = m->array[(pos-1)/2];
            m->array[(pos-1)/2] = aux;
            pos = (pos-1)/2;

        }
    }
}

void eliminarElemento(tipoMaxMonticulo *m, tipoElementoMaxMonticulo e){
    if(esVacio(*m)){
        printf("Error intentando borrar en maxMonticulo vacio\n");
    }
    else{
        int i = 0;
        int aux;
        while(i <= m->pos && m->array[i] != e){
            i++;
        }
        if(m->array[i] == e){
            m->array[i] = m->array[m->pos];
            m->array[m->pos] = -1;
            m->pos--;
            while(((i+1)*2 <= m->pos && m->array[i] < m->array[(i+1)*2])||(((i+1)*2)-1 <= m->pos && m->array[i] < m->array[((i+1)*2)-1])){
                if(m->array[(i+1)*2] > m->array[((i+1)*2)-1]){
                    aux = m->array[i];
                    m->array[i] = m->array[(i+1)*2];
                    m->array[(i+1)*2] = aux;
                    i = (i+1)*2;
                }
                else{
                    aux = m->array[i];
                    m->array[i] = m->array[((i+1)*2)-1];
                    m->array[((i+1)*2)-1] = aux;
                    i = ((i+1)*2)-1;
                }
            }
        }
        else{
            printf("Elemento no encontrado\n");
        }

    }
}
