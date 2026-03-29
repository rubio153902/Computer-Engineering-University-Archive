#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

typedef struct {
    int secuencia, pidEmisor;
} mensaje;

int main(){
    int fdab,fdba;
    pid_t pid_a;
    mensaje Mimsg;
    mkfifo("fifoej2AB",0666);
    mkfifo("fifoej2BA",0666);
    fdab = open("fifoej2AB", O_WRONLY);
    fdba = open("fifoej2BA", O_RDONLY);
    pid_a = getpid();
    Mimsg.secuencia = 0;
    while(Mimsg.secuencia<10){
        //printf("PADRE LEE: SEC %i  PID: %i\n",Mimsg.secuencia,Mimsg.pidEmisor);
        Mimsg.secuencia++;
        write(fdab,&Mimsg.secuencia,sizeof(Mimsg.secuencia));

        write(fdab,&pid_a,sizeof(pid_a));

        read(fdba,&Mimsg.secuencia,sizeof(Mimsg.secuencia));

        read(fdba,&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));
        }
    printf("ADIOS!\n");
    close(fdab);
    close(fdba);
    return 0;

}
