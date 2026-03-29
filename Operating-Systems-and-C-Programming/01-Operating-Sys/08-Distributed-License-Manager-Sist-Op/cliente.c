#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <signal.h>
#include <ctype.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <string.h>

char mensaje[50], nombreFIFO[30];
int semID, fdFifo, numLicencias, HaObtenidoLicencias = 0;

struct sembuf LicenciasDisponibles;//Revisar si hay licencias suficientes
struct sembuf DevuelveLicenciasDisponibles;//libera las licencias utilizadas
struct sembuf BloqueoReg;//cierro
struct sembuf DesBloqueoReg;//al acabar



void signalHandler(int signum) {
    if(HaObtenidoLicencias == 1){

        sprintf(mensaje, "Liberadas %d licencias al proceso %d\n", numLicencias, getpid());

        semop(semID, &BloqueoReg, 1);
        printf("Accedo al semaforo de registro para enviar el mensaje de salida en SIGINT\n");
        fdFifo = open(nombreFIFO, O_WRONLY);
        printf("IDFIFO: %d\n", fdFifo);
        printf("\x1b[33mMensaje preparado: %s\x1b[0m", mensaje);
        if(write(fdFifo,mensaje,strlen(mensaje)*sizeof(char)) == -1){
                printf("ERROR AL TRATAR DE ESCRIBIR EN EL FIFO.\n");
                exit(EXIT_FAILURE);
        }
        semop(semID, &DesBloqueoReg, 1);
        semop(semID, &DevuelveLicenciasDisponibles, 1);
        printf("Desbloqueo Semaforos en la llamada SIGINT\n");


        close(fdFifo);
        printf("Cierro fifo\n");
    }

    exit(0);

}

int main(int argc, char* argv[]) {//                        ./cliente clave numLicencias nombreFIFO periodo

    int clave, periodo;
    signal(SIGINT,signalHandler);
    key_t key;
    strcpy(nombreFIFO, argv[3]);
    if (argc != 5){
        printf("Cantidad de argumentos incorrectos\n");
        exit(EXIT_FAILURE);
    }
    else{
        clave = atoi(argv[1]);
        numLicencias = atoi(argv[2]);
        periodo = atoi(argv[4]);

        LicenciasDisponibles.sem_num = 0;//indice del semaforo
        LicenciasDisponibles.sem_op = -numLicencias;
        LicenciasDisponibles.sem_flg = 0;

        DevuelveLicenciasDisponibles.sem_num = 0;//indice del semaforo
        DevuelveLicenciasDisponibles.sem_op = numLicencias;
        DevuelveLicenciasDisponibles.sem_flg = 0;

        BloqueoReg.sem_num = 1;
        BloqueoReg.sem_op = -1;
        BloqueoReg.sem_flg = 0;

        DesBloqueoReg.sem_num = 1;
        DesBloqueoReg.sem_op = 1;
        DesBloqueoReg.sem_flg = 0;

        printf("Recivo \nclave: %d\nnumLicencias: %d\nnombreFiFo: %s\nperiodo: %d\n", clave, numLicencias, argv[3], periodo);

        key = ftok("/tmp/",clave);
        if (key == -1){
            printf("Error en la creacion de clave.\n");
            exit(EXIT_FAILURE);
        }
        printf("creo clave %d\n", key);
        semID = semget(key,2 , 0666);
        if (semID == -1){
                printf("Error al obtener grupo semaforico.\n");
                exit(EXIT_FAILURE);
            }

        printf("\x1b[31mEspero a que haya licencias disponibles para acceder al sistema.\n\x1b[0m");
        semop(semID, &LicenciasDisponibles, 1);
        HaObtenidoLicencias = 1;
        printf("\x1b[32mLicencias disponibles, accedo al sitema.\n\x1b[0m");

        fdFifo = open(argv[3], O_WRONLY);
        sprintf(mensaje, "Concedidas %d licencias al proceso %d\n", numLicencias, getpid());

        printf("\x1b[33mMensaje preparado: %s\x1b[0m", mensaje);

        semop(semID, &BloqueoReg, 1);
        printf("IDFIFO: %d\n", fdFifo);
        if(write(fdFifo,mensaje,strlen(mensaje)*sizeof(char)) == -1){
            printf("ERROR AL TRATAR DE ESCRIBIR EN EL FIFO.\n");
            exit(EXIT_FAILURE);
        }
        sleep(1);
        semop(semID, &DesBloqueoReg, 1);
        close(fdFifo);
        printf("Desbloqueo semaforo de registro\n");

        sleep(periodo);
        printf("\x1b[36mperiodo esperado, envio señal SIGINT.\n\x1b[0m");
        kill(getpid(), SIGINT);
    }
    return 0;

}
