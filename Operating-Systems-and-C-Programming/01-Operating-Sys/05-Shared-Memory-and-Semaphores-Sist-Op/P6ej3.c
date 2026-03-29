//usare la memoria compartida de el ej 2 para comprobar que se hace bien
#include <sys/types.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <unistd.h>
#include <signal.h>
#include <sys/sem.h>


int main(int argc, char* argv[]) {//./P6ej3 <Clave> <posi>
    key_t clave = (key_t)atoi(argv[1]);
    int pos = atoi(argv[2]);
    int *entero;
    int shmid, semID, val;

    struct sembuf accion2;//al acabar
    accion2.sem_num = 0;
    accion2.sem_op = 1;
    accion2.sem_flg = 0;
    struct sembuf accion1;//para empezar, cerrado?
    accion1.sem_num = 0;
    accion1.sem_op = -1;
    accion1.sem_flg = 0;


    semID = semget(clave,1 , 0);
    printf("Esperando al semaforo a ponerse en verde\n");
    semop(semID, &accion1, 1);
    shmid = shmget(clave, 0, 0);
    entero = (int *)shmat(shmid,NULL,0);


    val = entero[pos];
    for(int i=0;i<10;i++){
        printf("%d, ",entero[i]);
    }
    printf("\nen la Zona de memoria compartida en la posicion %d el valor es %d\n", pos, val);
    sleep(10);
    printf("Me dormi pa joder\n");
    shmdt(entero);
    semop(semID, &accion2, 1);
    return 0;
}
