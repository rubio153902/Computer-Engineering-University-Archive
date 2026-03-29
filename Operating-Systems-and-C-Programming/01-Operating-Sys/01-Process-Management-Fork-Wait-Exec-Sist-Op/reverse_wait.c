#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main () {
    int *status;

    if (fork() == 0) { /* Proceso hijo */
        if (fork() == 0) { /* Proceso hijo */
            if (fork() == 0) { /* Proceso hijo */
                if (fork() == 0) { /* Proceso hijo */
                    if (fork() == 0) { /* Proceso hijo */
                        printf("Soy el 5 hijo\n");
                    }
                    else{
                        wait(status);
                        sleep(1);
                        printf("Soy el 4 hijo\n");
                    }
                }
                else{
                    wait(status);
                    sleep(1);
                    printf("Soy el 3 hijo\n");
                }
            }
            else{
                wait(status);
                sleep(1);
                printf("Soy el 2 hijo\n");
            }
        }
        else{
            wait(status);
            sleep(1);
            printf("Soy el 1 hijo\n");
        }
    }
    else { /* Proceso padre */
        wait(status);
        sleep(1);
        printf("Soy el padre\n");
    }
    return 0;
}
