#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define F 8
#define C 256

void main(){
    int i, j;
    double v[F][C], res;
    FILE *f;
    f=fopen("traza.txt","w");
    for (j=0; j<C; j++){
        for (i=0; i<F; i++){
            fprintf(f, "%p ", &v[i][j]);
        }
    }

}
    /*
    for (j=0; j<C; j++){
        for (i=0; i<F; i++){
            fprintf(f, "%p ", &v[i][j]);
        }
    }

    */

    /*
    double v[F], res;
    FILE *f;
    f=fopen("traza.txt","w");
    for (i=0 ;i<F ; i++) {
        res=res+v[i];
        fprintf(f, "%p ", &v[i]);
    }
    */

    /*
    for (j=0; j<F; j++){
        for (i=0; i<C; i++){
            fprintf(f, "%p ", &v[i][j]);
        }
    }
    for (j=0; j<C; j++){
        for (i=0; i<F; i++){
            fprintf(f, "%p ", &v[i][j]);
        }
    }
    */

