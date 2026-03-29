
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


int main(int argc, char *argv[]) {
  if (argc < 4) {
    printf("di IP y puerto y mensaje\n");
    exit(-1);
  }
  
  char *direccion_ip_en_txt = argv[1];
  int puerto = atoi( argv[2]);
  char *mensaje = argv[3];

  in_addr_t dirip = inet_addr(direccion_ip_en_txt);

  printf("Establecer conexion TCP con \n");
  printf("dirección IP: %s ( 0x%08x ) \n",direccion_ip_en_txt,ntohl(dirip));
  printf("puerto: %u \n",puerto);


  int s = socket(AF_INET,SOCK_STREAM,0);

    
  struct sockaddr_in remoto;
  remoto.sin_family = AF_INET;
  remoto.sin_addr.s_addr = dirip;
  remoto.sin_port = htons( puerto );


  int r = connect(s,(struct sockaddr *)&remoto,sizeof(remoto));
  if ( r != 0 ) {
    printf("La conexión no se ha establecido\n");
    exit(-1);
  }
  
  printf("Estoy hablando con el remoto!!!\n");
  FILE *sock_stream = fdopen(s, "r+");
  setbuf(sock_stream, NULL);
  
  fprintf(sock_stream, "%s", argv[3]);
  fprintf(sock_stream, "\n");
  /*char buf[201];

  printf("Dejo hablar al otro lado hasta que cierre...\n");
  int fin=0;
  int leidos;
  while ( !fin ) {
      leidos = read(s,buf,200);
      //leidos = recv(s,buf,200,0);
      if ( leidos > 0 ) {
          buf[leidos] = 0;
          //buf[leidos] = '\x00';
          printf("< ( %u ) [ %s ]\n",leidos,buf);
      } else {
          fin=1;
      }
  }  
  */
}


