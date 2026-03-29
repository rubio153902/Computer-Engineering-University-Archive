#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
int main (int argc, char* argv[]) {
    int *status;
    char* programa = argv[1];
    pid_t pid;
    pid = fork();
    if (pid == 0){
        execl(programa,programa,NULL);
    }
    else{
        wait(status);
    }

    return 0;
}
