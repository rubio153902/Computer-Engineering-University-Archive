#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <poll.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>


#define MAX 200
#define N 40

bool login();
void pideInfo();

int s,r;
char lineabuf[MAX];
char nombre[N];
char contrasenia[N];
char *direccion_ip_en_txt;
int puerto ;
FILE *cliente_credentials, *sock_stream;

int main(int argc, char *argv[]) {
    // ./cliente <ip> <puerto> [<userid> <secreto>]
    direccion_ip_en_txt = argv[1];
    puerto = atoi( argv[2]);

    if (argc < 3) {
        printf("di IP y puerto \n");
        exit(-1);
    }
    if(argc == 5){
        cliente_credentials = fopen("cliente_credentials.txt", "w");
        fprintf(cliente_credentials, "%s ", argv[3]);
        fprintf(cliente_credentials, "%s", argv[4]);
        strcpy(nombre,argv[3]);
        strcpy(contrasenia, argv[4]);
    }
    else{
        //scanear todo y cuando haga LOGIN nombre mirar si esta y si esta entonces enviarlo
        cliente_credentials = fopen("cliente_credentials.txt", "r");
        fscanf(cliente_credentials,"%s",nombre);
        fscanf(cliente_credentials,"%s",contrasenia);
    }
    fclose(cliente_credentials);
    printf("Autenticando a usuario %s\n", nombre);

    in_addr_t dirip = inet_addr(direccion_ip_en_txt);

    printf("Establecer conexion TCP con \n");
    printf("dirección IP: %s ( 0x%08x ) \n",direccion_ip_en_txt,ntohl(dirip));
    printf("puerto: %u \n",puerto);


    s = socket(AF_INET,SOCK_STREAM,0);

        
    struct sockaddr_in remoto;
    remoto.sin_family = AF_INET;
    remoto.sin_addr.s_addr = dirip;
    remoto.sin_port = htons( puerto );

    r = connect(s,(struct sockaddr *)&remoto,sizeof(remoto));
    if ( r != 0 ) {
        perror("La conexión no se ha establecido\n");
        exit(-1);
    }

    sock_stream = fdopen(s, "r+");

    setbuf(sock_stream, NULL);
    char accion[MAX];
    memset(accion, '\0', sizeof(accion));
    bool SeHaLogeado = false;
    bool cierroCliente = false;

    struct pollfd fds[2];
    memset(fds, 0, sizeof(fds));


    fds[0].fd = s;
    fds[0].events = POLLIN;

    fds[1].fd = STDIN_FILENO;
    fds[1].events = POLLIN;
    while(!cierroCliente ){


        if(!SeHaLogeado){
            printf("\nIntroduce una accion valida(LOGIN/INFO/LISTA):\n");
        }
        if(SeHaLogeado){//Estado autenticado
            printf("1- consultar nombre\n2- cambiar nombre\n3- cerrar conexion\n");
        }
        int activity = poll(fds, 2, -1); // Esperar indefinidamente a que ocurra actividad
        if (activity < 0) {
            perror("poll failed\n");
            exit(EXIT_FAILURE);
        }

        if(fds[0].revents & POLLIN){


            if(fgets(lineabuf, MAX,sock_stream) == NULL){
                printf("Servidor ha cerrado la conexion\n");
                fclose(sock_stream);
                cierroCliente = true;
            }
            sscanf(lineabuf, "%s", accion);
            if(strcmp(accion, "UPTIME")  == 0){
                printf("%s\n", lineabuf);
            }
        }

        if(fds[1].revents & POLLIN){
            fflush(stdin);
            fgets(accion,MAX,stdin);

            strtok(accion, " \n");

            if(strcmp(accion, "INFO")  == 0){
                fprintf(sock_stream,"INFO\n");
                pideInfo();
            }
            else if(strcmp(accion, "LOGIN")  == 0 && !SeHaLogeado){
                SeHaLogeado = login();

            }
            else if(strcmp(accion, "LISTA")  == 0){
                fprintf(sock_stream,"LISTA\n");
                fgets(lineabuf,MAX,sock_stream);
                while(strcmp(lineabuf, "E\n")  != 0){
                    printf("%s", lineabuf);
                    fgets(lineabuf,MAX,sock_stream);
                }
            }
            else if(strcmp(accion, "1")  == 0 && SeHaLogeado){
                fprintf(sock_stream,"GETNAME\n");
                fgets(lineabuf,MAX,sock_stream);
                printf("Consultando nombre: %s",lineabuf);
            }
            else if(strcmp(accion, "2")  == 0 && SeHaLogeado){
                fprintf(sock_stream,"SETNAME\n");
                printf("Que nombre quieres: ");
                fflush(stdin);
                fgets(lineabuf,MAX,stdin);
                fprintf(sock_stream,"%s", lineabuf);
            }
            else if(strcmp(accion, "3")  == 0 && SeHaLogeado){
                fclose(sock_stream);
                cierroCliente = true;
            }
            else{
                printf("Accion no valida.\n");
            }



        }
    }

    return 0;
}



bool login(){

    int pos, nReto;
    char accion[N];

    fprintf(sock_stream,"LOGIN %s\n", nombre);

    fflush(stdin);
    fgets(lineabuf,MAX,sock_stream);
    while ( strcmp(lineabuf, "LOGIN OK\n")  != 0 && strcmp(lineabuf, "LOGIN FAIL\n")  != 0) {

        sscanf(lineabuf, "%s %d %d", accion, &pos, &nReto);
        printf("%s",lineabuf);

        fprintf(sock_stream,"RESPUESTA %c\n", contrasenia[pos % strlen(contrasenia)]);
        printf("RESPUESTA %c\n\n",contrasenia[pos % strlen(contrasenia)]);
        fflush(stdin);
        fgets(lineabuf,MAX,sock_stream);

    }
    if(strcmp(lineabuf, "LOGIN OK\n")  == 0){
        printf("Autenticado OK\n");
        return true;

    }
    else{
        printf("Error en la autenticacion.\n");
        return false;

    }
}

void pideInfo(){
    fgets(lineabuf,MAX,sock_stream);//recibe del servidor
    printf("%s\n", lineabuf);
}
