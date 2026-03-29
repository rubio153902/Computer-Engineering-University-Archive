#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int main(int argc, char *argv[]) {
	int i, n;
    sscanf(argv[1],"%d",&n);

	for(i=0; i<n; i++) {
		printf("%s\n",argv[2]);
	}


	return 0;
}
