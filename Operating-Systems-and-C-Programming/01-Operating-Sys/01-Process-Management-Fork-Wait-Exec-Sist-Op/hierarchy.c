#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
int main () {
    int pid,pidB,pidC;
    int padre = 1;
        pid = fork();

        if (pid == -1) {
            printf("Error en la creación del proceso\n");
            exit (-1);
        }
        else if (pid == 0) { /* Proceso hijo */
            printf("Este es el proceso hijo B, cuyo padre es %ld\n", (long)getppid());
            pidB = fork();
            if (pidB == -1) {
                printf("Error en la creación del proceso\n");
                exit (-1);
            }
            else if (pidB == 0) { /* Proceso hijo */
                printf("Este es el proceso hijo C, cuyo padre es %ld\n",(long)getppid());
                pidC = fork();
                if (pidC == -1) {
                    printf("Error en la creación del proceso\n");
                    exit (-1);
                }
                else if (pidC == 0) { /* Proceso hijo */
                    printf("Este es el proceso hijo D, cuyo padre es %ld\n",(long)getppid());
                }
        }
        else { /* Proceso padre */
            printf("Este es el proceso padre A con ID %ld\n",
            (long)getpid());
        }
    }
    return 0;
}
