
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>

#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 2000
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
    
    //write(s, "INFO\n", 5);
    printf("Estoy hablando con el remoto!!!\n");
    sock_stream = fdopen(s, "r+");
    setbuf(sock_stream, NULL);
    char accion[MAX];
    memset(accion, '\0', sizeof(accion));
    bool SeHaLogeado = false;
    while(!SeHaLogeado){
        printf("\nIntroduce una accion valida(LOGIN/INFO):\n");
        fflush(stdin);
        fgets(accion,MAX,stdin);

        strtok(accion, " \n");

        if(strcmp(accion, "INFO")  == 0){
            fprintf(sock_stream,"INFO\n");
            pideInfo();
        }
        else if(strcmp(accion, "LOGIN")  == 0){
            SeHaLogeado = login();
        }
        else{
            printf("Accion no valida.\n");
        }

    
    }
    bool cierroCliente = false;
    while(!cierroCliente){//Estado autenticado
        printf("1- consultar nombre\n2- cambiar nombre\n3- cerrar conexion\n");
        fflush(stdin);
        fgets(accion,MAX,stdin);
        fprintf(sock_stream,"%s", accion);
        if(strcmp(accion, "1\n")  == 0){
            fgets(lineabuf,MAX,sock_stream);
            printf("Consultando nombre: %s",lineabuf);
        }
        if(strcmp(accion, "2\n")  == 0){
            printf("Que nombre quieres: ");
            fflush(stdin);
            fgets(lineabuf,MAX,stdin);
            fprintf(sock_stream,"%s", lineabuf);
        }
        if(strcmp(accion, "3\n")  == 0){
            fclose(sock_stream);
            cierroCliente = true;
        }


    }

    return 0;
}



bool login(){

    int pos, nReto;
    char melaPela[5];

    fprintf(sock_stream,"LOGIN %s\n", nombre);

    fflush(stdin);
    fgets(lineabuf,MAX,sock_stream);
    while ( strcmp(lineabuf, "LOGIN OK\n")  != 0 && strcmp(lineabuf, "LOGIN FAIL\n")  != 0) {

        sscanf(lineabuf, "%s %d %d", melaPela, &pos, &nReto);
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
