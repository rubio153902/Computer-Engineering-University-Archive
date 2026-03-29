#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <signal.h>
#include <ctype.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <string.h>

int semID, fdFifo;
char nombreFIFO[30];

void signalHandler(int signum) {
    kill(0, SIGINT);
    while (waitpid(-1, NULL, WNOHANG) > 0);
    semctl(semID, 0,  IPC_RMID);
    semctl(semID, 1,  IPC_RMID);
    close(fdFifo);
    unlink(nombreFIFO);
    exit(0);
}

int main(int argc, char* argv[]){//                                                 ./servidor clave numLicencias nombreFIFO [ficheroDeLog]
    char** logger;
    int clave, numLicencias;
    key_t key;
    int pid;
    signal(SIGINT,signalHandler);



    if (argc < 4 || argc > 5){
        printf("Cantidad de argumentos incorrectos");
        exit(EXIT_FAILURE);
    }
    else{
        printf("ARGC: %d\n",argc);
        clave = atoi(argv[1]);
        numLicencias = atoi(argv[2]);
        printf("\x1b[35mRecivo \nclave: %d\nnumLicencias: %d\nnombreFiFo: %s\n\x1b[0m", clave, numLicencias, argv[3]);
        strcpy(nombreFIFO,argv[3]);
        mkfifo(nombreFIFO,0666);
        key = ftok("/tmp/",clave);
        if (key == -1){
            printf("Error en la creacion de clave.\n");
            exit(EXIT_FAILURE);
        }
        printf("\x1b[33mCreo clave %d\n\x1b[0m", key);
        semID = semget(key,2 , IPC_CREAT | 0666);
        if (semID == -1){
            printf("Error en la creacion del grupo semaforico.\n");
            exit(EXIT_FAILURE);
        }
        semctl(semID, 0, SETVAL, numLicencias); //gestionar el número de licencias
        semctl(semID, 1, SETVAL, 1); //control de acceso al registro de peticiones

        pid = fork();
        if (pid == -1){
            printf("Error en la creacion del programa logger.\n");
            exit(EXIT_FAILURE);
        }
        if (pid == 0){                                                                                              //logger
            printf("\x1b[36mSoy el hijo y redirigo entrada a stdin desde fifo %s.\n\x1b[0m", argv[3]);
            fdFifo = open(argv[3], O_RDWR);
            dup2(fdFifo, STDIN_FILENO);
            printf("\x1b[35mEntrada redirigida.\n\x1b[0m");

            if(argc == 5){//si exsiste fichero ejecuto con el.
                printf("\x1b[31mEjecuto ./logger %s\n\x1b[0m",argv[4]);
                execl("./logger", "./logger", argv[4], NULL);
            }
            else{
                printf("\x1b[33mEjecuto ./logger\n\x1b[0m");
                execl("./logger", "./logger", NULL);
            }

        }
        else{                                                                                                        //servidor
            printf("\x1b[32mSoy el papa y espero palcidamente.\n\x1b[0m");
            wait(NULL);
        }
    }
    return 0;
}
