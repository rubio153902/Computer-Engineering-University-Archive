#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/select.h>

typedef struct {
    int secuencia, pidEmisor;
} mensaje;

int main(){
    mensaje Mimsg;
    int pipe12[2],pipe21[2], *status;
    pid_t pid,pid_p,pid_h;
    Mimsg.secuencia = 0;
    fd_set L12,E12,L21,E21;
    pipe(pipe12);
    pipe(pipe21);
    fcntl(pipe12[0], F_SETFL, O_NONBLOCK);
    fcntl(pipe12[1], F_SETFL, O_NONBLOCK);
    fcntl(pipe21[0], F_SETFL, O_NONBLOCK);
    fcntl(pipe21[1], F_SETFL, O_NONBLOCK);

    if(pid = fork() == 0){
        pid_h = getpid();
        close(pipe12[1]);
        close(pipe21[0]);
        while(Mimsg.secuencia<10){
            FD_ZERO(&L12);
            FD_SET(pipe12[0],&L12);
            select(pipe12[0]+1,&L12,NULL,NULL,NULL);

            read(pipe12[0],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            FD_ZERO(&L12);
            FD_SET(pipe12[0],&L12);
            select(pipe12[0]+1,&L12,NULL,NULL,NULL);

            read(pipe12[0],&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));

            //printf("HIJO LEE: SEC %i  PID: %i\n",Mimsg.secuencia,Mimsg.pidEmisor);

            Mimsg.secuencia++;

            FD_ZERO(&E21);
            FD_SET(pipe21[1],&E21);
            select(pipe21[1]+1,NULL,&E21,NULL,NULL);

            write(pipe21[1],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            FD_ZERO(&E21);
            FD_SET(pipe21[1],&E21);
            select(pipe21[1]+1,NULL,&E21,NULL,NULL);

            write(pipe21[1],&pid_h,sizeof(pid_h));
        }
        printf("ADIOS!\n");

    }
    else{
        pid_p = getpid();
        close(pipe12[0]);
        close(pipe21[1]);
        while(Mimsg.secuencia<10){

            //printf("PADRE LEE: SEC %i  PID: %i\n",Mimsg.secuencia,Mimsg.pidEmisor);

            Mimsg.secuencia++;

            FD_ZERO(&E12);
            FD_SET(pipe12[1],&E12);
            select(pipe12[1]+1,NULL,&E12,NULL,NULL);

            write(pipe12[1],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            FD_ZERO(&E12);
            FD_SET(pipe12[1],&E12);
            select(pipe12[1]+1,NULL,&E12,NULL,NULL);

            write(pipe12[1],&pid_p,sizeof(pid_p));

            FD_ZERO(&L21);
            FD_SET(pipe21[0],&L21);
            select(pipe21[0]+1,&L21,NULL,NULL,NULL);

            read(pipe21[0],&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            FD_ZERO(&L21);
            FD_SET(pipe21[0],&L21);
            select(pipe21[0]+1,&L21,NULL,NULL,NULL);

            read(pipe21[0],&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));


        }
        wait(status);
        printf("ADIOS!\n");
    }

    return 0;
}
