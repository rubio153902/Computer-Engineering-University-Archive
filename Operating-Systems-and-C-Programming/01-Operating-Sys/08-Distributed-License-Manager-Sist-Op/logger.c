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

char mensaje[50], ficheroDeLog[50] = "pantalla";
int contador, fdTxT, STDOUT_OG;

void signalHandler(int signum) {
    if(strcmp(ficheroDeLog,"pantalla") != 0){
        fprintf(stderr, "\nRedirigo la salida a la pantalla de nuevo. \n");
        printf("Redirigo la salida a la pantalla de nuevo.");
        dup2(STDOUT_OG, STDOUT_FILENO);
        printf("Registradas %d peticiones en el fichero %s\n", contador, ficheroDeLog);
    }
    else{
        printf("\nRegistradas %d peticiones en %s\n", contador, ficheroDeLog);
    }
    close(fdTxT);
    exit(0);
}

int main(int argc, char* argv[]){//./logger [ficheroDeLog]
    fd_set LeoFifo;
    signal(SIGINT,signalHandler);
    printf("\x1b[0mSe ha ejecutado el logger\n");

    if(argc == 2){//redirige la salida en caso de recibir el fichero
        printf("Redirigo salida a %s.\n", argv[1]);
        strcpy(ficheroDeLog, argv[1]);
        fdTxT = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if(fdTxT == -1){
            perror("ERROR AL ABRIR EL ARCHIVO\n");
            exit(EXIT_FAILURE);
        }
        STDOUT_OG = dup(STDOUT_FILENO);//guardo el directorio original de stdout antes de redireccionarlo.
        dup2(fdTxT, STDOUT_FILENO);
        fprintf(stderr, "\x1b[31mSalida redirigida.\n\x1b[0m");
    }

    while(1){

        scanf("%[^\n]", mensaje);//fgets
        getchar();
        printf("%s\n", mensaje);
        fprintf(stderr, "\x1b[32mDEBUGG MSG: %s\n\x1b[0m", mensaje);
        contador++;


    }

    kill(getpid(), SIGINT);
    return 0;
}
