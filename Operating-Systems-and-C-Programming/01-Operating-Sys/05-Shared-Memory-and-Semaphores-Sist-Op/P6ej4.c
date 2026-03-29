#include <sys/types.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <unistd.h>
#include <signal.h>
#include <sys/sem.h>


int main(int argc, char* argv[]) {//./P6ej2 <valor> <tamano>
    const char *pathname = "/home/alumno/Escritorio/P6/";
    int projectID = getpid();
    key_t clave = ftok(pathname,projectID);
    printf("%d\n",clave);
    int val = atoi(argv[1]);
    int tamano = atoi(argv[2]);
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
    if (semID == -1) {
        perror("Error en semget");
        exit(EXIT_FAILURE);
    }
    semctl(semID, 0, SETVAL, 0);
    shmid = shmget(clave, sizeof(int)*tamano, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("Error en shmget");
        exit(EXIT_FAILURE);
    }
    entero = (int *)shmat(shmid,NULL,0);


    for(int i=0;i<tamano;i++){
        entero[i] = val;
    }
    for(int i=0;i<tamano;i++){
        printf("%d\n",entero[i]);
    }
    shmdt(entero);
    sleep(7);
    semop(semID, &accion2, 1);
    printf("Semaforo en verde\n");
    sleep(5);//tiempo pa que m de pa ejecutar otros procesos XD
    printf("He terminado de esperar\n");
    semop(semID, &accion1, 1);
    semctl(semID, 0,  IPC_RMID);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
