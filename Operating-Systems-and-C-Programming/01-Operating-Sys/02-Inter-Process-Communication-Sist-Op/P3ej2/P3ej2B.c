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
    mensaje Mimsg;
    pid_t pid_b;
    fdab = open("fifoej2AB", O_RDONLY);
    fdba = open("fifoej2BA", O_WRONLY);
    pid_b = getpid();
    Mimsg.secuencia = 0;
    while(Mimsg.secuencia<10){

            read(fdab,&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            read(fdab,&Mimsg.pidEmisor,sizeof(Mimsg.pidEmisor));

            //printf("HIJO LEE: SEC %i  PID: %i\n",Mimsg.secuencia,Mimsg.pidEmisor);

            Mimsg.secuencia++;
            write(fdba,&Mimsg.secuencia,sizeof(Mimsg.secuencia));

            write(fdba,&pid_b,sizeof(pid_b));
        }
    printf("ADIOS!\n");
    close(fdab);
    close(fdba);
    return 0;

}
