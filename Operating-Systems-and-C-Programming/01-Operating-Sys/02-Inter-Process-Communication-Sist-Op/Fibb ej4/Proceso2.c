#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>


int main(){
    int fd23,fd32,fd21,b=1,i;
    mkfifo("P23",0666);
    mkfifo("P21", 0666);
    fd23 = open("P23", O_WRONLY);
    fd21 = open("P21", O_WRONLY);
    fd32 = open("P32", O_RDONLY);
    for(i=0;i<=10;i++){

        write(fd23,&b,sizeof(b));

        write(fd21,&b,sizeof(b));

        read(fd32,&b,sizeof(b));
    }
    close(fd21);
    close(fd23);
    close(fd32);
    return 0;

}
