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
    key_t clave = ftok("/tmp/", atoi(argv[1]));
    msgID = msgget(clave, 0666 | IPC_CREAT);
    while(message.i < 10){
        msgrcv(msgID, &message, sizeof(Mensaje) - sizeof(long), 1, 0);
        printf("Mensaje recibido con i: %d y mensaje = %s \n",message.i, message.msg);
        sleep(atoi(argv[2]));
        printf("He esperado %d segundos en el programa 2 \n", atoi(argv[2]) );
    }
    msgctl(msgID, IPC_RMID, NULL);
    return 0;

}
