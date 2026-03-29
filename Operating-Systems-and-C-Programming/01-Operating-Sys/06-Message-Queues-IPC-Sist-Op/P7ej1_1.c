#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

typedef struct{
   long tipo;
   char msg[50];
   int i;
}Mensaje;

int main(int argc,char* argv[]){
    Mensaje message;
    int msgID;
    message.tipo = 1;
    message.i = 1;
    strcpy(message.msg, "Look at my feet");
    key_t clave = ftok("/tmp/", atoi(argv[1]));
    msgID = msgget(clave, 0666 | IPC_CREAT);
    while(message.i <= 10){
        printf("Mensaje enviado con i: %d y mensaje = %s \n",message.i, message.msg);
        msgsnd(msgID, &message, sizeof(Mensaje) - sizeof(long), 0);
        message.i++;
        sleep(atoi(argv[2]));
        printf("He esperado %d segundos en el programa 1 \n", atoi(argv[2]) );
    }
    return 0;

}
