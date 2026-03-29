#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>


int main(){
    int fd23,fd32,fd13,a,b, i;
    mkfifo("P32",0666);
    fd23 = open("P23", O_RDONLY);
    fd13 = open("P13", O_RDONLY);
    fd32 = open("P32", O_WRONLY);
    printf("0, 1, ");
    for(i=0;i<=10;i++){
            sleep(1);

            read(fd13,&a,sizeof(a));

            read(fd23,&b,sizeof(b));

            b = a+b;
            printf("%i, ",b);
            fflush(stdout);

            write(fd32,&b,sizeof(b));

        }
        printf("\n");
    close(fd23);
    close(fd13);
    close(fd32);
    return 0;

}
