#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>


int main(){
    int fd13,fd21,a=0,i;
    mkfifo("P13",0666);
    fd13 = open("P13", O_WRONLY);
    fd21 = open("P21", O_RDONLY);
    for(i=0;i<=10;i++){

        write(fd13,&a,sizeof(a));

        read(fd21,&a,sizeof(a));
    }
    close(fd21);
    close(fd13);
    return 0;

}
