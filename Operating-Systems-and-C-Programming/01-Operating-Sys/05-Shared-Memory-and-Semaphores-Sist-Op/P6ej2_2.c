#include <sys/types.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <unistd.h>
#include <signal.h>
#include <sys/sem.h>


int main(int argc, char* argv[]) {//./P6ej1 <Clave> <posi> <valor>
    key_t clave = (key_t)atoi(argv[1]);
    int pos = atoi(argv[2]);
    int val = atoi(argv[3]);
    int *entero;
    int shmid, semID;

    struct sembuf accion2;//al acabar
    accion2.sem_num = 0;
    accion2.sem_op = 1;
    accion2.sem_flg = 0;
    struct sembuf accion1;//para empecar, cerrado?
    accion1.sem_num = 0;
    accion1.sem_op = -1;
    accion1.sem_flg = 0;


    semID = semget(clave,1 , 0);
    semop(semID, &accion1, 1);
    shmid = shmget(clave, 0, 0);
    entero = (int *)shmat(shmid,NULL,0);


    entero[pos] = val;
    for(int i=0;i<10;i++){
        printf("%d\n",entero[i]);
    }
    sleep(10);
    printf("Me dormi pa joder\n");
    shmdt(entero);
    semop(semID, &accion2, 1);
    return 0;
}
