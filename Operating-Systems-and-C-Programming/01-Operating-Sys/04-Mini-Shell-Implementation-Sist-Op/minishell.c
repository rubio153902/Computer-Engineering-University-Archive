#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include "fragmenta.h"

int crea_procesos(char* );
void admisiones (char** );

int main(){
    char cadena[50];

    while(1){
        printf ("minishell\\>");
        fflush(stdout);
        scanf("%[^\n]", cadena);
        getchar();
        if(strcmp(cadena, "exit") == 0){
            exit(0);
        }
        else{
            crea_procesos(cadena);
        }
    }
    return 0;
}


int crea_procesos(char* cadena){
    char **arg;
    int pid;
    pid = fork();
    if (pid < 0){
        printf("Error al crear hijo\n");
    }
    else if (pid ==0){
        arg = fragmenta(cadena);
        admisiones (arg);
        execvp (arg[0], arg);
        printf("Error al tratar de ejecutar el comando\n");
        exit (-1);
    }
    else{
        wait(NULL);
    }
}


void admisiones (char** arg){
    int i;
    for (i=0; arg[i]!= NULL; i++){
        if (strcmp (arg[i], "|")==0){
            char ** arg2;
            arg2 = (char **)&arg [i + 1];
            int tuberia[2], pid;
            pipe(tuberia);
            pid = fork();
            if (pid == 0){
                close (tuberia[0]);
                dup2(tuberia[1], 1);//stdout
                close (tuberia [1]);
                free (arg[i]);
                arg[i] = NULL;
                execvp (arg[0], arg);
                printf ("Error en tuberia de  escritura\n");
                exit (-20);
            }
            else if (pid > 0){
                close (tuberia[1]);
                dup2(tuberia[0], 0);// a stdin
                close (tuberia [0]);
                execvp (arg2[0], arg2);
                printf ("Error en tuberia de  lectura\n");
                exit (-30);
            }
            else if (pid < 0){
                printf ("Error en la creacion de hijo para tuberia\n");
                exit (-10);
            }
        }

        else if (strcmp (arg[i], ">")==0){
            int fd;
            fd = open (arg[i + 1], O_CREAT|O_WRONLY|O_TRUNC, 0600);
            dup2(fd, 1);//stdout
            close (fd);
            free (arg[i]);
            arg[i] = NULL;
            free (arg[i + 1]);
            arg[i + 1] = NULL;
            i++;
        }

        else if(strcmp (arg[i], "<")==0){
            int fd;
            fd = open (arg[i + 1], O_RDONLY);
            dup2(fd, 0);//a stdin
            close (fd);
            free (arg[i]);
            arg[i] = NULL;
            free (arg[i + 1]);
            arg[i + 1] = NULL;
            i++;
        }

        else if(strcmp (arg[i], ">>")==0){
            int fd;
            fd = open (arg[i + 1], O_CREAT|O_RDWR|O_APPEND, 0600);
            dup2(fd, 1);//a stdout
            close (fd);
            free (arg[i]);
            arg[i] = NULL;
            free (arg[i + 1]);
            arg[i + 1] = NULL;
            i++;
        }

    }
}
