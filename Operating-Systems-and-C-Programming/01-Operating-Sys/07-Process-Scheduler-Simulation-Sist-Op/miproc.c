#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s\n", argv[0]);
        return -1;
    }
    printf("HOLA\n");
    int duracion = atoi(argv[1]);
    printf("[PROCESO ACTIVO|%d] Sigue en funcionamiento, tiempo transcurrido: 0 segundos\n",getpid());
    for(int i = 1;i <= duracion;i++){
        sleep(1);
        printf("[PROCESO ACTIVO|%d] Sigue en funcionamiento, tiempo transcurrido: %d segundos\n",getpid(),i);
    }
    printf("ACABE!!\n");
    return 0;
}

