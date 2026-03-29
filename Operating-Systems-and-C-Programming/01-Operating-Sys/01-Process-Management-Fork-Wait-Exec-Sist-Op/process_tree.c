#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
int main () {
    int i,j;
    int *status;
    printf("Soy el padre del nivel 1 y mi pid es %d\n",getpid());
    for(i=0;i<2;i++){
        if(fork()==0){
            printf("\nSoy el hijo %d del nivel 2 y mi pid es %d y mi padre %d\n",i,getpid(),getppid());
            for(j=0;j<2;j++){
                if(fork()==0){
                    printf("\nSoy el hijo %d del nivel 3 y mi pid es %d y mi padre %d\n",j,getpid(),getppid());
                    exit (0);
                }

            }
            for(j=0;j<2;j++){
                    wait(status);
                }
            exit (0);
        }

    }
    for(i=0;i<2;i++){
        wait(status);
    }
    return 0;
}
