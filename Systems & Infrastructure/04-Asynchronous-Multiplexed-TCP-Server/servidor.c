#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdbool.h>
#include <time.h>

#define MAX 200




typedef struct{
	//int fd;
	FILE *socket_stream;
	char lineaEnviada[MAX];
	char lineaRecibida[MAX];
	char nomCli[MAX];
	int eventos;
    int reto;
	char usuario[MAX];
	char psswd[MAX];
	bool estaVerificado;
    bool pideCambioNombre;
    time_t client_time;
}T_cliente;

bool nomEncontrado(T_cliente*, int);
void enviaReto(T_cliente*, int);

FILE *socket_stream, *f;
int puerto, servidor_socket, cliente_socket, max_clients;
char lineabuf[MAX], userfile[MAX];

time_t server_time, tiempo_refresco;
int eventosSrvr;

int main(int argc, char *argv[]) {// ./servidor <puerto> <conexiones> <userfile> <numero_retos_login> <tiempo_refresco>
    // ./servidor 8006 10 userfile.txt 5


    tiempo_refresco = 0;
    if (argc < 5) {
        printf("Uso: %s <puerto> <conexiones> <userfile> <numero_retos_login> <tiempo_refresco>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    if (argc == 6) {
        tiempo_refresco = (long int)atoi(argv[5]);
    }
    puerto = atoi(argv[1]);
    max_clients = atoi(argv[2]);
    strcpy(userfile,argv[3]);
    eventosSrvr = atoi(argv[4]);
    server_time = time(NULL);

    T_cliente clientes[max_clients + 1];
    int server_fd, client_fds[max_clients], client_count = 0;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Crear socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configurar la estructura de la dirección
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(puerto);

    // Asignar dirección al socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address))<0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Escuchar conexiones
    if (listen(server_fd, max_clients) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    struct pollfd fds[max_clients + 1];
    memset(fds, 0, sizeof(fds));

	
    fds[0].fd = server_fd;
    fds[0].events = POLLIN;

    printf("Server listening on port %d\n", puerto);
    printf("Server empezara a enviar UPTIME una vez un cliente este loggeado\n");
    while (1) {

        int activity = poll(fds, client_count + 1, 1000); // Esperar un segundo a que ocurra actividad

        if (activity < 0) {
            perror("poll failed");
            exit(EXIT_FAILURE);
        }

        // Nuevo cliente se está conectando
        if (fds[0].revents & POLLIN) {
            int new_socket;
            if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0) {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            // Agregar el nuevo cliente a la matriz de descriptores de archivo
            if (client_count < max_clients) {
                client_fds[client_count++] = new_socket;
                fds[client_count].fd = new_socket;
                clientes[client_count].socket_stream = fdopen(new_socket, "r+");
                setbuf(clientes[client_count].socket_stream, NULL);
                clientes[client_count].estaVerificado = false;
                strcpy(clientes[client_count].usuario, "invitado");
                clientes[client_count].pideCambioNombre = false;

                fds[client_count].events = POLLIN;
                printf("Nueva conexion, socket fd es %d\n", new_socket);
                printf("%d usuarios conectados.\n", client_count);
            } else {
                printf("Nueva conexion denegada, numero maximo de clientes alcanzado\n");
                close(new_socket);
            }
        }

        // Comprobar los eventos de E/S para los clientes existentes


        for (int i = 1; i <= client_count; ++i) {
            time_t tiempo_cli_activo = time(NULL) - clientes[i].client_time;
            time_t tiempo_sv_activo = time(NULL) - server_time;
            if(tiempo_refresco != 0 && clientes[i].estaVerificado){
                if((tiempo_cli_activo) % tiempo_refresco == 0){
                     fprintf(clientes[i].socket_stream,"UPTIME %ld %ld\n", tiempo_sv_activo, tiempo_cli_activo);
                }
            }

            if (fds[i].revents & POLLIN) {




                if (fgets(lineabuf, MAX,clientes[i].socket_stream) == NULL) {
                    // Cliente cerró la conexión
                    fclose(clientes[i].socket_stream);
                    close(fds[i].fd);
                    printf("Cliente desconectado, socket fd es %d\n", fds[i].fd);
                    // Eliminar el descriptor de archivo del cliente desconectado
                    for (int j = i; j < client_count; ++j) {
                        clientes[j] = clientes[j+1];
                        fds[j] = fds[j + 1];
                        client_fds[j - 1] = client_fds[j];
                    }
                    --client_count;
                    printf("Usuarios en conexion actualmente: %d \n", client_count);

                } else {


                    char accion[MAX];
                    char accionAnt[MAX];
                    strtok(lineabuf, "\n");
                    printf("MSG RECIBIDO CLIENT %d: %s\n", i, lineabuf);

                    sscanf(lineabuf, "%s", accion);
                    printf("accion: %s\n\n", accion);
                    if(strcmp(accion, "INFO")  == 0){
                        fprintf(clientes[i].socket_stream,"SERVIDOR ip: %s puerto: %d\n", inet_ntoa(address.sin_addr), puerto);
                    }
                        
                    else if(strcmp(accion, "LOGIN")  == 0 && !clientes[i].estaVerificado){
                        strcpy(clientes[i].nomCli, lineabuf + 6);

                        if(nomEncontrado(clientes, i)){
                            clientes[i].eventos = eventosSrvr;
                            enviaReto(clientes, i);
                            //reto eventos lo guardas envias el reto y sigues
                        }
                        else{
                            printf("CLIENTE DENEGADO NOMBRE NO ENCONTRADO\n");
                        }
                    }
                    else if(strcmp(accion, "RESPUESTA") == 0 && !clientes[i].estaVerificado){
                        sscanf(clientes[i].lineaEnviada, "%s", accionAnt);
                        if(strcmp(accionAnt, "RETO") == 0){
                            char respuesta;
                            sscanf(lineabuf, "%s %c", accion, &respuesta);
                            clientes[i].eventos--;
                            if(clientes[i].psswd[clientes[i].reto % strlen(clientes[i].psswd)] != respuesta){
                                fprintf(clientes[i].socket_stream,"LOGIN FAIL\n");
                                strcpy(clientes[i].lineaEnviada, "LOGIN FAIL\n");
                            }
                            
                            else if(clientes[i].eventos == 0){
                                fprintf(clientes[i].socket_stream,"LOGIN OK\n");
                                strcpy(clientes[i].lineaEnviada, "LOGIN OK\n");
                                printf("Usuario %s autentificado\n", clientes[i].nomCli);
                                clientes[i].estaVerificado = true;
                                clientes[i].client_time = time(NULL);
                            }
                            else{
                                enviaReto(clientes, i);
                            }
                        }
                        else{
                            printf("ERROR RETO NO DETECTADO\n");
                        }


                    }
                    else if(strcmp(accion, "GETNAME")  == 0 && clientes[i].estaVerificado){
                        strcpy(clientes[i].lineaRecibida, "GETNAME\n");
                        fprintf(clientes[i].socket_stream,"%s\n", clientes[i].usuario);
                    }
                    else if(strcmp(accion, "SETNAME")  == 0 && clientes[i].estaVerificado){
                        strcpy(clientes[i].lineaRecibida, "SETNAME\n");
                        clientes[i].pideCambioNombre = true;
                    }
                    else if(clientes[i].pideCambioNombre){
                        clientes[i].pideCambioNombre = false;
                        strtok(accion, " \n");
                        strncpy(clientes[i].usuario, accion, MAX-1);
                    }



                    else if(strcmp(accion, "LISTA")  == 0 ){
                        fprintf(clientes[i].socket_stream,"LISTADO:\n");
                        for (int j = 1; j <= client_count; ++j) {
                            if(i == j){
                                fprintf(clientes[i].socket_stream," Y %s\n", clientes[j].usuario);
                            }
                            else{
                                fprintf(clientes[i].socket_stream," U %s\n", clientes[j].usuario);
                            }

                        }
                        fprintf(clientes[i].socket_stream,"E\n");
                    }


                }
            }
        }
    }
    return 0;
}

bool nomEncontrado(T_cliente *clientes, int i){
    f = fopen(userfile, "r");
    char NomLeido[MAX];
    while(!feof(f) && strcmp(clientes[i].nomCli, NomLeido) != 0){
        fscanf(f, "%s", NomLeido);
        fscanf(f, "%s", clientes[i].psswd);
    }

    if(strcmp(clientes[i].nomCli, NomLeido) == 0){
        return true;
    }
    return false;
}



void enviaReto(T_cliente *clientes, int i){
    clientes[i].reto = rand();
    fprintf(clientes[i].socket_stream,"RETO %d %d\n", clientes[i].reto, clientes[i].eventos);
    snprintf(clientes[i].lineaEnviada, MAX, "RETO %d %d\n", clientes[i].reto, clientes[i].eventos);
}
