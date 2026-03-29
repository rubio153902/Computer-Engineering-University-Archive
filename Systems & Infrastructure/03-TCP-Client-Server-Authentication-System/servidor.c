#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 200
#define N 40

void Menu();
bool login();
bool nomEncontrado();

FILE *sock_stream, *f;
char *direccion_ip, psswd[N], id[N];
int puerto, servidor_socket, cliente_socket;
char lineabuf[MAX], nomCli[N], psswd[N], melaPela[MAX];


int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s <ip> <puerto>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    direccion_ip = argv[1];
    puerto = atoi(argv[2]);

    servidor_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (servidor_socket == -1) {
        perror("Error al crear el socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in direccion_servidor;
    memset(&direccion_servidor, 0, sizeof(direccion_servidor));
    direccion_servidor.sin_family = AF_INET;
    direccion_servidor.sin_addr.s_addr = inet_addr(direccion_ip);
    direccion_servidor.sin_port = htons(puerto);

    if (bind(servidor_socket, (struct sockaddr *)&direccion_servidor, sizeof(direccion_servidor)) < 0) {
        perror("Error al hacer bind");
        exit(EXIT_FAILURE);
    }

    if (listen(servidor_socket, 1) < 0) {
        perror("Error al escuchar");
        exit(EXIT_FAILURE);
    }


    printf("Esperando conexiones en %s:%d...\n", direccion_ip, puerto);
    
    while (1) {
        struct sockaddr_in cliente_addr;
        socklen_t cliente_len = sizeof(cliente_addr);

        cliente_socket = accept(servidor_socket, (struct sockaddr *)&cliente_addr, &cliente_len);
        if (cliente_socket < 0) {
            perror("Error al aceptar la conexión");
            continue;
        }


        sock_stream = fdopen(cliente_socket, "r+");
        setbuf(sock_stream, NULL);


        bool cliente_Desactivado, seHaLoggeado;
        cliente_Desactivado = false;

        char accion[6];
        while(!cliente_Desactivado){

            fgets(lineabuf,MAX,sock_stream);
            strtok(lineabuf, "\n");

            if(strcmp(lineabuf, "INFO")  == 0){
                fprintf(sock_stream,"SERVIDOR ip: %s puerto: %d\n", inet_ntoa(cliente_addr.sin_addr), puerto);
            }

            if(strlen(lineabuf) > 5){
                strncpy(accion, lineabuf, 5);
                strcpy(nomCli, lineabuf + 6);
                if(strcmp(accion, "LOGIN")  == 0){
                    seHaLoggeado = login();
                    if(seHaLoggeado){
                        fprintf(sock_stream,"LOGIN OK\n");
                        Menu();
                        cliente_Desactivado = true;
                        printf("Cliente desconectado\n");
                    }
                    else{
                        fprintf(sock_stream,"LOGIN FAIL\n");
                    }
                }
            }

        }

        
        close(cliente_socket);
    }
    close(servidor_socket);

    return 0;
}



bool nomEncontrado(){

    f = fopen("userfile.txt", "r");

    while(!feof(f) && strcmp(nomCli, melaPela) != 0){
        fscanf(f, "%s", melaPela);
        fscanf(f, "%s", psswd);
    }

    if(strcmp(nomCli, melaPela) == 0){
        return true;
    }
    return false;
}

bool login(){
    int eventos, reto, fail;
    eventos = rand() % 10 +1;
    fail = 1;

    char respuesta, MeLaPela[10];

    if(nomEncontrado()){

        while(eventos > 0 && fail == 1){
            printf("\nQuedan un total de %d eventos\n", eventos);
            reto = rand();
            fprintf(sock_stream,"RETO %d %d\n", reto, eventos);

            printf("RETO enviado %d\n", reto);

            fgets(lineabuf,MAX,sock_stream);
            sscanf(lineabuf,"%s %c", MeLaPela, &respuesta);

            strtok(lineabuf, " \n");
            printf("%s %c y espera %c\n", lineabuf, respuesta, psswd[reto % strlen(psswd)]);//tengo que comprobar que es correcta

            if(reto > strlen(psswd) && psswd[reto % strlen(psswd)] != respuesta){
                fail = 0;
            }
            eventos--;
        }
        if (fail == 1){
            return true;
        }
    }
    printf("CLIENTE DENEGADO NOMBRE O PASSWORD INCORRECTOS\n");
    return false;

}

void Menu(){
    bool cierroCliente = false;
    char nom[N], accion[MAX];
    strcpy(nom, "invitado");

    while(!cierroCliente){
        fgets(accion,N,sock_stream);
        strtok(accion, " \n");
        if(strcmp(accion, "1")  == 0){
            fprintf(sock_stream,"%s\n", nom);
        }
        if(strcmp(accion, "2")  == 0){
            fgets(accion,MAX,sock_stream);
            strtok(accion, " \n");
            strncpy(nom, accion, MAX-1);
        }
        if(strcmp(accion, "3")  == 0){
            cierroCliente = true;
        }

    }

}
