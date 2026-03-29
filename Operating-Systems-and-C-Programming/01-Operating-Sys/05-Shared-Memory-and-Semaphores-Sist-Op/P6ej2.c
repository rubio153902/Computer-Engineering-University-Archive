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
    int shmid,semID;


    struct sembuf accion2;//al acabar
    accion2.sem_num = 0;
    accion2.sem_op = 1;
    accion2.sem_flg = 0;
    struct sembuf accion1;//para empecar, cerrado?
    accion1.sem_num = 0;
    accion1.sem_op = -1;
    accion1.sem_flg = 0;

    semID = semget(clave,1 , IPC_CREAT | 0666);
    semctl(semID, 0, SETVAL, 0);
    shmid = shmget(clave, 40, IPC_CREAT | 0666);
    entero = (int *)shmat(shmid,NULL,0);


    entero[pos] = val;
    for(int i=0;i<10;i++){
        printf("%d\n",entero[i]);
    }
    shmdt(entero);
    semop(semID, &accion2, 1);

    sleep(5);
    printf("He terminado de esperar\n");
    semop(semID, &accion1, 1);
    semctl(semID, 0,  IPC_RMID);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
