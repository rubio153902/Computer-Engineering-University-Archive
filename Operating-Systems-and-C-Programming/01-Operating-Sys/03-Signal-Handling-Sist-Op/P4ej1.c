#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int contador = 0;
pid_t pid;

void handler1(int s){
	printf("\nLa señal %d SIGUSR1 ha sido recibida.      [%d]\n",contador, getpid());
    contador=contador + 2;
    kill(getppid(),SIGUSR2);

}

void handler2(int s){
    printf("\nLa señal %d SIGUSR2 ha sido recibida.      [%d]\n",contador, getpid());
    contador=contador + 2;
    kill(pid,SIGUSR1);
    if (contador>=10){
        printf("Procesos Terminados\n");
        kill(pid,SIGINT);
        kill(getpid(),SIGINT);
    }
}

int main(){
    signal(SIGUSR1,handler1);
    signal(SIGUSR2,handler2);
    pid = fork();
    if(pid == 0){
        while(1){

        }
	}
	else{//padre
        contador = 1;
		kill(pid,SIGUSR1);
		while(1){

		}

	}

}