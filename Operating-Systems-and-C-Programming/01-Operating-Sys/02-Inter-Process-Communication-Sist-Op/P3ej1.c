#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct {
    int secuencia, pidEmisor;
} mensaje;

int main(){
    mensaje Mimsg;
    int pipe12[2],pipe21[2], *status;
    pid_t pid,pid_p,pid_h;
    Mimsg.secuencia = 0;
    pipe(pipe12);
    pipe(pipe21);
    if(pid = fork() == 0){
        pid_h = getpid();
        close(pipe12[1]);
        close(pipe21[0]);
        while(Mimsg.secuencia<10){

            read(pipe12[0],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            read(pipe12[0],&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));

            Mimsg.secuencia++;
            write(pipe21[1],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            write(pipe21[1],&pid_h,sizeof(pid_h));
        }
        printf("ADIOS!\n");

    }
    else{
        pid_p = getpid();
        close(pipe12[0]);
        close(pipe21[1]);
        while(Mimsg.secuencia<10){

            Mimsg.secuencia++;
            write(pipe12[1],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            write(pipe12[1],&pid_p,sizeof(pid_p));

            read(pipe21[0],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            read(pipe21[0],&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));


        }
        wait(status);
        printf("ADIOS!\n");
    }

    return 0;
}