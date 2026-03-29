#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/msg.h>
#include "fragmenta.h"
#include <stdlib.h>
#include <sys/ipc.h>
#include <signal.h>
#include <ctype.h>



int idMensaje;

typedef struct mensaje{
    long tipo;
    int prio;
    int niv;
    pid_t pid;
    char nombre[100];
}Mensaje;

int exec(int niv, int pid, char** programa);
void signalHandler(int signum) {
    kill(0, SIGINT);
    while (waitpid(-1, NULL, WNOHANG) > 0);
    msgctl(idMensaje,IPC_RMID,NULL);
    exit(0);
}

int main(int argc, char* argv[]){
    pid_t pid;
    key_t key;
    int fp,estaTerminado;
    Mensaje msg;
    char** programa;
    signal(SIGINT,signalHandler);
    if(argc == 2){
        fp = open(argv[1],O_RDONLY);
        if(fp == -1){
            perror("ERROR AL ABRIR EL ARCHIVO\n");
            exit(EXIT_FAILURE);
        }
        dup2(fp,0);
        close(fp);
    }
    key = ftok("/tmp/",69);
    if(key == -1){
        perror("ERROR AL GENERAR LA CLAVE\n");
        exit(EXIT_FAILURE);
    }
    idMensaje = msgget(key, 0666 | IPC_CREAT);
    if(idMensaje == -1){
        perror("ERROR AL CREAR LA COLA\n");
        exit(EXIT_FAILURE);
    }
    pid = fork();
    if(pid == -1){
        perror("ERROR AL CREAR LOS HIJOS\n");
        exit(EXIT_FAILURE);
    }
    else if(pid == 0){
        printf("[%d] inicio el planificador\n",getpid());
        while(1){
            msgrcv(idMensaje,&msg,sizeof(Mensaje) - sizeof(long),-5,0);
            printf("[%d] Mensaje recibido\n",(int)getpid());
            programa = fragmenta(msg.nombre);
            estaTerminado = exec(msg.niv,msg.pid,programa);
            if(estaTerminado == -1){ //ERROR
                kill(getppid(),SIGINT);
            }
            else if(estaTerminado != 0){
                msg.pid = estaTerminado;
                msgsnd(idMensaje,&msg,sizeof(Mensaje) - sizeof(long),0);//Lo reencolo
            }
        }
    }
    else{
        printf("[%d] inicio el encolador\n",getpid());
        while(scanf("%d %d %[^\n]",&msg.niv,&msg.prio,msg.nombre) != EOF){
            msg.pid = 0;
            if(msg.niv == 3){
                msg.tipo = (long)(msg.niv + msg.prio - 1);
            }
            else{
                msg.tipo = (long)msg.niv;
            }
            msgsnd(idMensaje,&msg,sizeof(Mensaje) - sizeof(long),0);
            printf("[%d]Mensaje encolado\n",(int)getpid());
        }
        wait(NULL);
    }
        return 0;
}


int exec(int niv,int pid, char** programa){
    pid_t pid2,result;
    int status;
    if(pid != 0){
        kill(pid,SIGCONT);
        sleep(3);
        result = waitpid(pid,&status,WNOHANG);
        if(result == 0){
            kill(pid,SIGSTOP);
            return  pid;
        }
        else if(result > 0){
            return 0;
        }
    }
    else{
        pid2 = fork();
        if(pid2 == -1){
            perror("ERROR AL CREAR EL PROCESO EJECUTOR\n");
            exit(EXIT_FAILURE);
            return -1;
        }
        else if(pid2 == 0){
            execvp(programa[0],programa);
            perror("ERROR AL EJECUTAR EL PROGRAMA\n");
            exit(EXIT_FAILURE);
            return -1;
        }
        else{
            if(niv == 2){
                sleep(3);
                result = waitpid(pid2,&status,WNOHANG);
                if(result == 0){
                    kill(pid2,SIGSTOP);
                    return  pid2;
                }
                else if(result > 0){
                    return 0;
                }
            }
            else{
                wait(&status);
                return 0;
            }
        }
    }
}

