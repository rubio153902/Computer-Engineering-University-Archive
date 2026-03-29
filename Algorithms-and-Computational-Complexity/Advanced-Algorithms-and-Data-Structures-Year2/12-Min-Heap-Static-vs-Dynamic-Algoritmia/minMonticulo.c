#include<stdio.h>
#include<stdlib.h>
#include "minMonticulo.h"


void nuevoMinMonticulo(tipoMinMonticulo *m, int elem){
    m -> pos = -1;
    m -> numEl = elem;
    m -> array = (tipoElementoMinMonticulo*)malloc(elem * sizeof( tipoElementoMinMonticulo));
}

bool esVacio(tipoMinMonticulo m){
    return m.pos == -1;
}
bool estaLleno(tipoMinMonticulo m){
    return ((m.pos + 1) == m.numEl);
}
tipoElementoMinMonticulo devolverRaiz(tipoMinMonticulo m){
    return m.array[0];
}
void mostrarAnchura(tipoMinMonticulo m){
    if(!esVacio(m)){
        for(int i = 0; i<= m.pos; i++){
            printf("%d ", m.array[i]);
        }
        printf("\n");
    }

}
void insertarMinMonticulo(tipoMinMonticulo *m, tipoElementoMinMonticulo elem){
    if (estaLleno(*m))
		printf("\nERROR: El monticulo esta completo\n");
	else{
		int aux, posicion;
		m->pos++;
		//m -> array = (tipoElementoMinMonticulo*)realloc
		//						(sizeof((pos + 1)*tipoElementoMinMonticulo));
		posicion = m->pos;

		// El numero introducido se asigna a la primera posicion vacia
		m->array[posicion] = elem;

		// Mientras que la posicion exista i el padre sea mayor vamos intercambiando el numero
		// introducido
		while(posicion >= 0 && m->array[(posicion-1)/2] > m->array[posicion]){
			aux = m->array[posicion];
			m->array[posicion] = m->array[(posicion-1)/2];
			m->array[(posicion-1)/2] = aux;
			posicion = (posicion-1)/2;
		}

	}

}

void eliminarElemento(tipoMinMonticulo *m, tipoElementoMinMonticulo elem){
	int i = 0;
	bool salir = false;
	if (esVacio(*m))
			printf("\nERROR: El monticulo esta completo\n");
	else{
		while(m->array[i] != elem && i <= m -> numEl){
			i++;
		}
		if(m->array[i] == elem){
			tipoElementoMinMonticulo aux;
			m->array[i] = m->array[m->pos]; // no hay que cambiar nada porque queremos borrar el valor
			m->pos--;
			//m -> array = (tipoElementoMinMonticulo*)realloc
								//(sizeof((pos + 1)*tipoElementoMinMonticulo));
			while((i*2)+2 <= m->pos && !salir){ // entonces esto tambien verdadero (i*2)+1 <= m->pos


				if((m->array[i] > m->array[(i*2)+2])
				 || (m->array[i] > m->array[(i*2)+1])){

					//intercambiar por hijo menor
					if(m->array[(i*2)+2] > m->array[(i*2)+1]){
						aux = m->array[(i*2)+1];
						m->array[(i*2)+1] = m->array[i];
						m->array[i] = aux;
						i = (i*2)+1; //seguir comprobando hacia dcha
					}
					else{
						aux = m->array[(i*2)+2];
						m->array[(i*2)+2] = m->array[i];
						m->array[i] = aux;
						i = (i*2)+2; //seguir comprobando hacia dcha
					}
				}else{
					salir = true;
				}

			}
			if((i*2)+1 <= m->pos && !salir){// Hay que comprobar puede que toque solo un hijo
				if(m->array[i] > m->array[(i*2)+1]){
					aux = m->array[(i*2)+1];
					m->array[(i*2)+1] = m->array[i];
					m->array[i] = aux;
				}
			}

		}
	}
}
