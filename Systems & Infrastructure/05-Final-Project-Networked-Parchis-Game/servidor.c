//SE SUPONE QUE YA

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
#include <math.h>


#define MAX 200


#define TABLERO 28;
#define TAMPASILLO 2;

typedef struct ficha{
    int posicion;
    int final;
    bool estaEncasa;
    bool estaEnPasillo;
    bool estaEnSeguro;
    bool haGanado;
    bool estaEnBarrera;
    bool puedeEntrar;
    char color;
    int num; //para diferenciar fichas
} Ficha;

typedef struct jugador{
    char color;
    Ficha *fichas[4];
    bool existo;
    int clientNum;
    int ultimoMueve;
}Jugador;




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
    int numJugador;
}T_cliente;

void inicializarFicha(Ficha *ficha,char color, int casillas,int num);
void mandarCasa(Ficha *ficha);
int lanzar_dado();
bool alguna_en_casa(Ficha *fichas[]);
bool mueve_ficha(int dado, int mover, Ficha *fichas[],int casillas,Ficha *fichasTotales[]);
void cambiarFicha(Ficha *ficha,int casillas,Ficha *fichaseq[],Ficha *fichas[],int mover);
bool hayBarrera(Ficha *fichas[]);
bool caeEnBarrera(Ficha *ficha,int num,Ficha *fichas[]);
void buscaBarreras(Ficha *fichas[],int barreras[]);
bool EstanCasaTodas(Ficha *fichas[]);
bool HaGanado(Ficha *fichas[]);

char colores[5];
int cantidadJugando = 0;
bool nomEncontrado(T_cliente*, int);
void enviaReto(T_cliente*, int);
int casillas;
bool HaComido;
char fichaComida[MAX];
bool fichaGanado = false;

FILE *socket_stream, *f;
int puerto, servidor_socket, cliente_socket, max_clients;
char lineabuf[MAX], userfile[MAX];

time_t server_time, tiempo_refresco;
int eventosSrvr;
bool reunion;
Jugador jugadores[4];
Ficha *fichas_total[16];
int numJugadores = 0;
int cuentaseis = 0;
int casillas;


int main(int argc, char *argv[]) {// ./servidor <puerto> <casillas> <conexiones> <userfile>
    // ./servidor 5000 28 6 usuarios.txt
    srand(time(NULL));
    for(int i = 0; i<4 ; i++){
        jugadores[i].existo = false;

    }
    strcpy(colores, "ARXV");
    reunion = true;
    tiempo_refresco = 0;

    if (argc < 5) {
        printf("Uso: %s <puerto> <casillas> <conexiones> <userfile>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    if (argc == 6) {
        tiempo_refresco = (long int)atoi(argv[5]);
    }

    puerto = atoi(argv[1]);
    casillas = atoi(argv[2]);
    if(casillas == 64){
        printf("Tablero de 64 no implementado\n");
    }
    casillas = 28;
    max_clients = atoi(argv[3]);
    strcpy(userfile,argv[4]);
    eventosSrvr = 10;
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
            if (client_count < max_clients && reunion) {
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
                if(!reunion){
                    FILE *new_socket_stream = fdopen(new_socket, "r+");
                    fprintf(new_socket_stream,"PARTIDA EN CURSO\n");
                    sleep(1);
                    fclose(new_socket_stream);
                }
                printf("Nueva conexion denegada, numero maximo de clientes alcanzado\n");
                close(new_socket);
            }
        }

        // Comprobar los eventos de E/S para los clientes existentes
        if(reunion && cantidadJugando >= 4){
            char msg[MAX];
            sprintf(msg, "START %d ",casillas);
            for (int i = 0; i < 4; ++i) {
                if(jugadores[i].existo){
                    char colorete[2];
                    strcat(msg, clientes[jugadores[i].clientNum].nomCli);
                    colorete[0] = jugadores[i].color;
                    colorete[1] = '\0';
                    strcat(msg, colorete);
                    strcat(msg, " ");
                }
            }
            for (int i = 1; i <= client_count; ++i) {
                fprintf(clientes[i].socket_stream,"%s\n", msg);

            }
            reunion = false;
        }
        if(reunion){
            for (int i = 1; i <= client_count; ++i) {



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

                    } else if(reunion){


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

                        if((strcmp(accion, "JUGADOR")  == 0 || strcmp(accion, "JUGADORSTART")  == 0) && clientes[i].estaVerificado){
                            if(cantidadJugando < 4){
                                clientes[i].numJugador = cantidadJugando;
                                jugadores[clientes[i].numJugador].color = colores[clientes[i].numJugador];
                                jugadores[clientes[i].numJugador].clientNum = i;
                                jugadores[clientes[i].numJugador].existo = true;
                                for (int j = 0; j < 4; j++){
                                    jugadores[clientes[i].numJugador].fichas[j] = (Ficha *)malloc(sizeof(Ficha));
                                    inicializarFicha(jugadores[clientes[i].numJugador].fichas[j],jugadores[clientes[i].numJugador].color,casillas,j+1);
                                    int desplazamiento = 4 * (numJugadores);
                                    fichas_total[j + desplazamiento] = jugadores[clientes[i].numJugador].fichas[j] ;
                                }
                                fprintf(clientes[i].socket_stream,"%c\n", jugadores[clientes[i].numJugador].color);
                                printf("\n COLOR ENVIADO: %c \n", jugadores[clientes[i].numJugador].color );
                                if(strcmp(accion, "JUGADOR")  == 0 ){
                                    cantidadJugando++;
                                    numJugadores++;
                                }
                                else{
                                    cantidadJugando = cantidadJugando + 3;
                                    numJugadores ++;
                                }
                            }
                            else{
                                fprintf(clientes[i].socket_stream,"JUGADOR RECHAZADO\n");
                            }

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
        if(!reunion){ // LA PARTIDA AQUI HA EMPEZADO
            for (int i = 0; i < 4; ++i) {
                if(jugadores[i].existo){
                    int dado = -1;
                    char accion[MAX];
                    int mueve = -1;
                    char txtMover[10];
                    int cuentaseis = 0;
                    do{
                        dado = lanzar_dado();
                        fprintf(clientes[jugadores[i].clientNum].socket_stream,"TURNO %d\n", dado);
                        if(cuentaseis == 3){
                            mandarCasa(jugadores[i].fichas[jugadores[i].ultimoMueve]);
                            fprintf(clientes[jugadores[i].clientNum].socket_stream,"CASA %d\n", jugadores[i].ultimoMueve);
                            cuentaseis = 0;
                            //mandar a casa la ultima dicha movida

                        }

                        bool movida = false;
                        do{

                            fgets(lineabuf, MAX,clientes[jugadores[i].clientNum].socket_stream);
                            sscanf(lineabuf, "%s %s", accion, txtMover);
                            printf("%s\n", lineabuf);
                            if(strcmp(accion, "MOVER")  == 0){
                                if(strcmp(txtMover, "NO")  == 0){
                                    fprintf(clientes[jugadores[i].clientNum].socket_stream,"MOVIDA OK\n");
                                    movida=true;
                                }
                                else{
                                    mueve = atoi(txtMover);
                                    mueve--;
                                    if(mueve_ficha(dado,mueve,jugadores[i].fichas,28,fichas_total)){
                                        //mueve_ficha(dado,mueve,jugadores[i].fichas,28,fichas_total)
                                        fprintf(clientes[jugadores[i].clientNum].socket_stream,"MOVIDA OK\n");
                                        jugadores[i].ultimoMueve = mueve;
                                        movida=true;
                                        char msg[MAX];
                                        sprintf(msg, "MOVIDA %s%c %d ", txtMover, jugadores[i].color, dado);

                                        for (int j = 0; j < 4; ++j) {
                                            if(i != j && jugadores[j].existo){
                                                fprintf(clientes[jugadores[j].clientNum].socket_stream,"%s\n", msg);
                                            }
                                        }

                                        if(HaComido){

                                            //fichaComida es un String contiene la ultima ficha comida en formato ColorNumero
                                            /*
                                            * Emplan yo quiero que a la funcion le pases un string que me devuelva R1
                                            * (ficha roja 1 creo que las llamais asi) por
                                            * ejemplo si esa es la k se ha comido pa hacer el siguiente print
                                            * guardalo en msg si eso y asi no cambias el print
                                            *
                                            *
                                            * EL PLAN ES MANDAR A TOD EL MUNDO "COMIDA R1" ---->
                                            *
                                            */
                                            HaComido = false;
                                            for (int j = 0; j < 4; ++j) {
                                                if(jugadores[j].existo){
                                                    fprintf(clientes[jugadores[j].clientNum].socket_stream,"COMIDA %s\n", fichaComida);
                                                }
                                            }
                                            //la comida la mandaremos pa casa
                                            //mandarCasa(&jugadores[i].fichas[jugadores[i].ultimoMueve],casillas);
                                        }

                                    }
                                    else{
                                        fprintf(clientes[jugadores[i].clientNum].socket_stream,"MOVIDA ERROR\n");
                                    }

                                }

                            }
                            else{
                                fprintf(clientes[jugadores[i].clientNum].socket_stream,"INDICA <MOVER <N de ficha>>  has sacado %d\n", dado);
                            }
                        }while(!movida);
                        if(dado == 6){
                            printf("El jugador ha sacado un 6 le devuelvo el turno\n");
                            cuentaseis++;

                        }
                        else if(dado!=6){
                            cuentaseis = 0;
                        }
                    }while(dado == 6);
                }

            }


            char tablero[4000];
            strcpy(tablero, "");
            for (int j = 0; j < 4; ++j) { //IR CREANDO MSG CON CADA BRO
                if(jugadores[j].existo){
                    if(jugadores[j].color == 'A'){
                        strcat(tablero, "\n\nAZUL: \n");
                    }
                    else if(jugadores[j].color == 'R'){
                        strcat(tablero, "\n\nROJO: \n");
                    }
                    else if(jugadores[j].color == 'X'){
                        strcat(tablero, "\n\nAMARILLO: \n");
                    }
                    else{
                        strcat(tablero, "\n\nVERDE: \n");
                    }
                    for(int k = 0;k<4;k++){
                        char linea[MAX];
                        sprintf(linea, "pos:%d fic:%d%c casa:%d  win:%d  fin:%d\n",jugadores[j].fichas[k]->posicion,k+1,jugadores[j].color,jugadores[j].fichas[k]->estaEncasa,jugadores[j].fichas[k]->haGanado,jugadores[j].fichas[k]->final);
                        strcat(tablero, linea);
                    }
                }
            }
            for (int i = 1; i <= client_count; ++i){
                // AQUI IMPRIMO A TOD DIOS LAS FICHAS DE CADA UNO PA QUE VEAN COMO VA LA PARTIDA

                fprintf(clientes[i].socket_stream,"%s\n", tablero);

            }
            for (int i = 0; i < 4; ++i) {
                if(jugadores[i].existo){
                    if(HaGanado(jugadores[i].fichas)){

                        for (int j = 0; j < 4; ++j) {
                            if(i != j && jugadores[j].existo){
                                fprintf(clientes[jugadores[j].clientNum].socket_stream,"GANADOR %s\n", clientes[jugadores[i].clientNum].nomCli);
                            }
                        }
                        fprintf(clientes[jugadores[i].clientNum].socket_stream,"GANASTE\n");
                        for (int k = 1; k <= client_count; ++k){
                            fclose(clientes[k].socket_stream);
                            close(fds[k].fd);
                            printf("Cliente desconectado, socket fd es %d\n", fds[k].fd);
                            // Eliminar el descriptor de archivo del cliente desconectado
                            for (int l = k; l < client_count; ++l) {
                                clientes[l] = clientes[l+1];
                                fds[l] = fds[l + 1];
                                client_fds[l - 1] = client_fds[l];
                            }
                            --client_count;
                            printf("Usuarios en conexion actualmente: %d \n", client_count);
                            exit(0);
                        }

                    }
                }
            }
        }



    }


    return 0;
}




bool nomEncontrado(T_cliente *clientes, int i){
    printf("%s\n", userfile);
    f = fopen(userfile, "r");
    char NomLeido[MAX];
    while(!feof(f) && strcmp(clientes[i].nomCli, NomLeido) != 0){
        fscanf(f, "%s", NomLeido);
        fscanf(f, "%s", clientes[i].psswd);
    }
    printf("%s\n", userfile);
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

void inicializarFicha(Ficha *ficha,char color, int casillas,int num){
    ficha->estaEnPasillo = false;
    ficha->haGanado = false;
    ficha->estaEnBarrera = false;
    ficha->color = color;
    ficha->num = num;
    ficha->estaEncasa = true;
    ficha->posicion = -1; 
    ficha->puedeEntrar = false;
    if(casillas == 28){
        if(color == 'X'){
            ficha->final = 28;
        }
        else if(color == 'A'){
            ficha->final = 21;
        }
        else if(color == 'R'){
            ficha->final = 14;
        }
        else{
            ficha->final = 7;
        }
    }
    if(casillas == 68){
        if(color == 'X'){
            ficha->final = 68;
        }
        else if(color == 'A'){
            ficha->final = 17;
        }
        else if(color == 'R'){
            ficha->final = 34;
        }
        else{
            ficha->final = 51;
        }
    }
}

void mandarCasa(Ficha *ficha){
    ficha->estaEncasa = true;
    ficha->posicion = -1;
    ficha->puedeEntrar = false;
}

int lanzar_dado(){
    return (rand()%6+1);
}

bool alguna_en_casa(Ficha *fichas[]){
    for (int i = 0; i < 4; i++){
        if(fichas[i]->estaEncasa){
            return true;
        }
    }
    return false;    
}

bool mueve_ficha(int dado, int mover, Ficha *fichas[],int casillas,Ficha *fichasTotales[]){ //aqui hay que pasarle las fichas pq es una prueba, luego no hara falta pasarle por separado supongo, dios proveera

    
    if(fichas[mover]->haGanado || caeEnBarrera(fichas[mover],dado,fichasTotales)){
        printf("NO SE PUEDE MOVER ESTA FICHA\n");
        return false;
    }


    else{
        if(dado == 5){
            cuentaseis = 0;
            if(alguna_en_casa(fichas)){
                
                if(fichas[mover]->estaEncasa){
                    printf("SACANDO FICHA %c%d\n",fichas[mover]->color,mover);
                    fichas[mover]->estaEncasa = false;

                    if(fichas[mover]->color == 'X'){
                        fichas[mover]->posicion = 2;
                        cambiarFicha(fichas[mover],casillas,fichas,fichasTotales,mover);
                    }
                    else if(fichas[mover]->color == 'A'){
                        fichas[mover]->posicion = 23;
                        cambiarFicha(fichas[mover],casillas,fichas,fichasTotales,mover);
                    }
                    else if(fichas[mover]->color == 'R'){
                        fichas[mover]->posicion = 16;
                        cambiarFicha(fichas[mover],casillas,fichas,fichasTotales,mover);
                    }
                    else{
                        fichas[mover]->posicion = 9;
                        cambiarFicha(fichas[mover],casillas,fichas,fichasTotales,mover);
                    }
                    
                    return true;
                }

                else{
                    printf("HAY QUE MOVER UNA FICHA QUE ESTE EN CASA\n");
                    return false;
                }
            }
        }
        else if(dado == 6 && !fichas[mover]->estaEncasa){
            cuentaseis +=1;
            if(!alguna_en_casa(fichas)){
                dado = 7;
            }
            if(cuentaseis == 3){
                    printf("FICHA PA CASA\n");
                    mandarCasa(fichas[mover]);
                    cuentaseis = 0;
                    return true;
            }
            if(hayBarrera(fichas) && !fichas[mover]->estaEnBarrera){
                cuentaseis -=1; //Realmente no se ha movido la ficha asi que no se actualiza, queda feo, hay q ponerlo mas chuli
                printf("HAY QUE MOVER ALGUNA QUE ESTE EN BARRERA");
                return false;
            }
            
        }
        if(!fichas[mover]->estaEncasa){
            printf("moviendo %d manin\n",dado);
            fichas[mover]->posicion += dado;
            if(fichas[mover]->posicion > casillas){
                fichas[mover]->posicion -= casillas;
                fichas[mover]->puedeEntrar = true;
                if(fichas[mover]->posicion == 0){
                    fichas[mover]->posicion = -1;
                }
            }
            cambiarFicha(fichas[mover],casillas,fichas,fichasTotales,mover);
            return true;
        }
        else{

            printf("no se puede mover, esta en casa\n");

            return false;

        }
    }
}

void cambiarFicha(Ficha *ficha,int casillas,Ficha *fichaseq[],Ficha *fichas[],int mover){//Aqui le pasas TODAS las fichas
    //esta funcion es para cambiar todos los booleanose de la ficha
    if(ficha->posicion >= ficha->final && ficha->puedeEntrar){
        printf("ENTRANDO FICHA %c%d",ficha->color,mover+1);
        ficha->estaEnPasillo = true;
        ficha->posicion -= ficha->final;
    }
    int pasillo;
    if(casillas == 28){
        pasillo = 2;
    }
    else{
        pasillo = 7;
    }
    if(ficha->estaEnPasillo && ficha->posicion >= pasillo){
        ficha->haGanado = true;
        ficha->posicion = -1;
        fichaGanado = true;
    }
    if(casillas == 28){
        ficha->estaEnSeguro = (ficha->posicion == 2 || ficha->posicion == 5 || ficha->posicion == 7 || ficha->posicion == 9 || ficha->posicion == 12 || ficha->posicion == 14 || ficha->posicion == 16 || ficha->posicion == 19 || ficha->posicion == 21 || ficha->posicion == 23 || ficha->posicion == 26 || ficha->posicion == 28);
    }
    else{
        ficha->estaEnSeguro = (ficha->posicion == 5 || ficha->posicion == 12 || ficha->posicion == 17 || ficha->posicion == 22 || ficha->posicion == 29 || ficha->posicion == 34 || ficha->posicion == 39 || ficha->posicion == 46 || ficha->posicion == 51 || ficha->posicion == 56 || ficha->posicion == 63 || ficha->posicion == 68);
    }
    if(ficha->estaEnBarrera){
        ficha->estaEnBarrera = false;//si mueves una que esta en barrera siempre va a dejar de estar en barrera
    }
    //checkear si cae en una casilla donde hay una ficha. No puede haber 2 pq eso se ha comprobado antes de esta funcion
    
    for(int i = 0; i <  8;i++){
        if(ficha->color != fichas[i]->color || ficha->num != fichas[i]->num){//Que no sea la misma ficha manin
            if(ficha->posicion == fichas[i]->posicion && ficha->posicion != -1 && fichas[i]->posicion != -1){//voy subidisimo hoy lo acabo, rhlm es top albumes de la historia
                if(ficha->color == fichas[i]->color || fichas[i]->estaEnSeguro){//barrera, cambiar para tablero cambiable
                    ficha->estaEnBarrera = true;
                    fichas[i]->estaEnBarrera = true;
                }
                else{//comes
                    mandarCasa(fichas[i]);
                    sprintf(fichaComida, "%c%d", fichas[i]->color, i+1);
                    HaComido = true;
                }
            }
        }
    }

}

bool hayBarrera(Ficha *fichas[]){
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < i; j++)
        {
            if(fichas[i]->posicion != -1 && fichas[i]->posicion == fichas[j]->posicion){
                return true;
            }
        }
        
    }
    return false;    
}

bool caeEnBarrera(Ficha *ficha,int num,Ficha *fichas[]){
    int barreras[8];
    buscaBarreras(fichas,barreras);
    /* for(int i = 0; i<8;i++){
        printf("bar:%d",barreras[i]);
    } */
    for (int i = 0; i < 8; i++){
        if(barreras[i] != -1 && ficha->posicion < barreras[i] && ficha->posicion + num >= barreras[i] && barreras[i] != 0){
            return true;
        }
    }
    return false;
}

void buscaBarreras(Ficha *fichas[],int barreras[]){ //Aqui le tienes q pasar todas las fichas del juego
    int k = 0;
    for(int i = 0; i<8;i++){
        barreras[i] = -1;
    }
    //CAMBIAR
    for (int i = 0; i < 8; i++){
        for(int j = i+1; j < 8;j++){
            if(!fichas[i]->estaEncasa && !fichas[i]->estaEnPasillo && !fichas[i]->haGanado && !fichas[j]->estaEncasa && !fichas[j]->estaEnPasillo && !fichas[j]->haGanado && fichas[i]->color == fichas[j]->color && fichas[j]->posicion != -1 && fichas[i]->posicion != -1 && fichas[i]->posicion == fichas[j]->posicion){
                //en este punto me quiero suicidar, no se si las comprobaciones estan bien pero intuyo q si
                barreras[k] = fichas[i]->posicion;
                //printf("tetas en k:%d, pos:%d ,i:%d,j:%d\n",k,fichas[i]->posicion,i,j);
                k++;
            }
        }
    }
}

bool EstanCasaTodas(Ficha *fichas[]){
    for(int p = 0;p<4;p++){
        if(!fichas[p]->estaEncasa && !fichas[p]->haGanado){
            return false;
        }
    }
    return true;
}

bool HaGanado(Ficha *fichas[]){
    for (int i = 0; i < 4; i++)
    {
        if(!fichas[i]->haGanado){
            return false;
        }
    }
    return true;
    
}
