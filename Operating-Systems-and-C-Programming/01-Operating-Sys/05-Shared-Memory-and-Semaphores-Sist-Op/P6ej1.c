#include <sys/types.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <unistd.h>
#include <signal.h>

int shmid;
void handler(int s){
    int c;
    printf("\nBorrar ZMC con ID: %d\n", shmid);
    c = shmctl(shmid, IPC_RMID, NULL);
    if ( c == -1) {
        perror("Error en shmctl");
        exit(EXIT_FAILURE);
    }
    exit(1);
}

int main(int argc, char* argv[]) {//./P6ej1 <tamano> <clave>

    int tamano = atoi(argv[1]);
    key_t clave = (key_t)atoi(argv[2]);
    signal(SIGINT,handler);

    shmid = shmget(clave, sizeof(int)*tamano, IPC_CREAT | 0666);
    printf("Tamano: %d\n", tamano);
    printf("Clave: %d\n",clave);
    if (shmid == -1) {
        perror("Error en shmget");
        exit(EXIT_FAILURE);
    }

    printf("Zona de memoria compartida creada con ID: %d\n", shmid);
    while(1){

    }


    return 0;
}
