#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int contador = 0, contando = 0;
pid_t pid;

void handler1(int s){
    printf("\nEl contador lleva un total de %d\n",contador);
    if (contando == 0){
        contando = 1;
        printf("Empezando a contar.\n");
    }
    else{
        contando = 0;
        printf("Parando de contar.\n");
    }
}

void handler2(int s){
    contador = 0;
}

int main(){
    int eleccion;
    signal(SIGUSR1,handler1);
    signal(SIGUSR2,handler2);
    pid = fork();
    if(pid == 0){
        while(1){
            if(contando == 1){
                sleep(1);
                contador++;
            }
        }
	}
	else{//padre

		while(1){
            printf("Eliga un numero para realizar la operacion \n1: Parar o continuar con el contador. \n2: Restablecer el contador a 0.\n0: Terminar el programa.\n");
            scanf("%d",&eleccion);
            switch (eleccion){
                case 0:
                    kill(pid,SIGINT);
                    kill(getpid(),SIGINT);
                    break;
                case 1:
                    kill(pid,SIGUSR1);
                    break;
                case 2:
                    kill(pid,SIGUSR2);
                    break;
            }
        sleep(1);
		}

	}

}
