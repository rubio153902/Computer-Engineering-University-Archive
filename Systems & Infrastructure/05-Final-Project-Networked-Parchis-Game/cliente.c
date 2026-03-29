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
char color;
int s,r;
char lineabuf[MAX];
char nombre[N];
char contrasenia[N];
char apodo[N];
char *direccion_ip_en_txt;
int puerto ;
FILE *cliente_credentials, *sock_stream;


bool soyJugador;
bool haEmpezado;
bool esMiTurno;
int main(int argc, char *argv[]) {// ./cliente <ip> <puerto> <nombre> <userid> <secreto>
    // ./cliente 10.1.2.101 5000 Joaquín rc87 3b838a88ff
    direccion_ip_en_txt = argv[1];
    puerto = atoi( argv[2]);
    haEmpezado = false;
    soyJugador = false;
    esMiTurno = false;

    if (argc < 6) {
        printf("di ./cliente <ip> <puerto> <nombre> <userid> <secreto>\n");
        exit(-1);
    }

    strcpy(apodo,argv[3]);
    strcpy(nombre,argv[4]);
    strcpy(contrasenia, argv[5]);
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
        if(SeHaLogeado && !soyJugador && !haEmpezado){//Estado autenticado
            printf("Indica si eres JUGADOR [START]\n");
        }
        int activity = poll(fds, 2, -1); // Esperar indefinidamente a que ocurra actividad
        if (activity < 0) {
            perror("poll failed\n");
            exit(EXIT_FAILURE);
        }

        if(fds[0].revents & POLLIN){

            memset(lineabuf, 0, sizeof(lineabuf));
            if(fgets(lineabuf, MAX,sock_stream) == NULL){
                printf("Servidor ha cerrado la conexion\n");
                fclose(sock_stream);
                cierroCliente = true;
            }
            sscanf(lineabuf, "%s", accion);
            if(strcmp(accion, "START")  == 0){
                printf("%s", lineabuf);
                haEmpezado = true;


            }
            else if(strcmp(accion, "PARTIDA")  == 0){
                printf("%s", lineabuf);
                fclose(sock_stream);
                cierroCliente = true;
            }
            else if(strcmp(accion, "TURNO")  == 0){
                printf("%s", lineabuf);
                esMiTurno = true;
                printf("ESCRIBE PARA ELEGIR MOVER + NUMERO de FICHA A MOVER \nElige una ficha a mover: \n");
            }
            else if(strcmp(lineabuf, "MOVIDA OK\n")  == 0){
                printf("%s", lineabuf);
                esMiTurno = false;
            }
            else if(strcmp(lineabuf, "MOVIDA ERROR\n")  == 0){
                printf("NO SE HA PODIDO REALIZAR EL MOVIMIENTO, VUELVA A INTENTARLO \n");

            }
            else{
                printf("%s", lineabuf);
            }
        }

        if(fds[1].revents & POLLIN){

            fflush(stdin);
            fgets(accion,MAX,stdin);
            sscanf(accion, "%s", lineabuf);

            if((!haEmpezado)){
                strtok(accion, "\n");
                if(strcmp(accion, "INFO")  == 0 && !haEmpezado){
                    fprintf(sock_stream,"INFO\n");
                    pideInfo();
                }
                else if(strcmp(accion, "LOGIN")  == 0 && !SeHaLogeado ){
                    SeHaLogeado = login();

                }
                else if(strcmp(accion, "LISTA")  == 0 && !haEmpezado){
                    fprintf(sock_stream,"LISTA\n");
                    fgets(lineabuf,MAX,sock_stream);
                    while(strcmp(lineabuf, "E\n")  != 0){
                        printf("%s", lineabuf);
                        fgets(lineabuf,MAX,sock_stream);
                    }
                }

                else if(strcmp(accion, "JUGADOR")  == 0 && SeHaLogeado && !haEmpezado && !soyJugador){
                    fprintf(sock_stream,"JUGADOR\n");
                    fgets(lineabuf,MAX,sock_stream);
                    strtok(lineabuf, " \n");
                    if(lineabuf[0] != 'J'){
                        soyJugador = true;
                        color = lineabuf[0];
                        printf(" A: Amarillo \n R:Rojo \n X:Amarillo \n V:Verde\n");
                        printf("The has unido a la partida con el color: %c\n", color);
                    }
                    else{
                        printf("PARTIDA EN CURSO JUGADOR RECHAZADO\n");
                    }
                }
                else if(strcmp(accion, "JUGADOR START")  == 0 && SeHaLogeado && !haEmpezado && !soyJugador){
                    fprintf(sock_stream,"JUGADORSTART\n");
                    fgets(lineabuf,MAX,sock_stream);
                    strtok(lineabuf, " \n");
                    if(lineabuf[0] != 'J'){
                        color = lineabuf[0];
                        printf("A: Amarillo \n R:Rojo \n X:Amarillo \n V:Verde\n");
                        printf("The has unido a la partida con el color: %c\n", color);
                        soyJugador = true;
                    }
                    else{
                        printf("PARTIDA EN CURSO JUGADOR RECHAZADO\n");
                    }

                }

                else{
                    printf("Accion no valida.\n");
                }



            }
            else if(esMiTurno && haEmpezado && soyJugador){
                if(strcmp(lineabuf, "MOVER")  == 0 ){
                    char comprobar[N];
                    sscanf(accion, "%s %s", lineabuf, comprobar);
                    if((strcmp(comprobar, "NO")  == 0) || (strcmp(comprobar, "1")  == 0) || (strcmp(comprobar, "2")  == 0) || (strcmp(comprobar, "3")  == 0) || (strcmp(comprobar, "4")  == 0)){
                        fprintf(sock_stream,"%s", accion);
                    }
                    else{
                        printf("Tienes que escribir MOVER NO o MOVER <ficha> siendo ficha un numero de 1 a 4\n");
                    }

                }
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
        printf("%s\n",lineabuf);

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
