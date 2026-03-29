#include "pilaEnterosDinamica.h"
#include <stdio.h>
typedef struct desastre{
	int numero_victimas, fecha, fecha_anterior_desastre;
} Desastre;
int main (){
    int total, fecha_ant, indice;
    tipoPila p;
    printf("Introduce el numero de desastres: ");
    scanf("%d", &total);
    Desastre desastres[total];
    nuevaPila (&p);
    for (int i = 0; i < total;i++){
        printf("Introduce el numero de victimas y la fecha: ");
        scanf("%d", &desastres[i].numero_victimas);
        scanf("%d", &desastres[i].fecha);

        fecha_ant = -1;
        while (!esNulaPila(p)){
            indice = cima (p);
            if (desastres[indice].numero_victimas > desastres[i].numero_victimas){
                fecha_ant = desastres[indice].fecha;
                break;
            }
            else
                desapilar (&p);
        }
        if (fecha_ant == -1){
            desastres[i].fecha_anterior_desastre = 0;
        }
        else
             desastres[i].fecha_anterior_desastre = fecha_ant;
        apilar (&p, i);
    }
    for (int i = 0; i < total;i++){
        printf ("%d %d %d\n",desastres[i].numero_victimas, desastres[i].fecha, desastres[i].fecha_anterior_desastre);
    }

}
