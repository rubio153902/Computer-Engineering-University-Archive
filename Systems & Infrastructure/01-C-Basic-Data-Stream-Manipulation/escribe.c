#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int main(int argc, char *argv[]) {
	int i, n;
	char *filename;
	FILE *f;
	char buf[256];


	if(argc < 2) {
		printf("ERROR MENOS ARGUMENTOS DE LOS QUE PIDE");
	}
	else {
		
	
        sscanf(argv[2],"%d",&n);

        f = fopen(argv[1], "w");
        if(f == NULL) {
            printf("No puedo abrir el fichero %s\n", argv[1]);
        }
        printf(">");
        fgets(buf, 255, stdin);
        
        for(i=0; i<n; i++) {
            fprintf(f,  "%d: %s",i+1, buf);
        }

    }

	fclose(f);


	return 0;
}
