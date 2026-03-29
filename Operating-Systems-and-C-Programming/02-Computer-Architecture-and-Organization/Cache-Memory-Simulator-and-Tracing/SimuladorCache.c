 #include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_CONJUNTOS 2048
#define MAX_ASOCIATIVIDAD 16
#define MAX_VICTIM 32

int Tcache, Tlinea, Asociatividad, Victim;
int numConjuntos;

long int cache[MAX_CONJUNTOS][MAX_ASOCIATIVIDAD];
long int victimCache[MAX_VICTIM];


/*
 * funcion: rangoBits
 * Entrada: unsigned long int n, int bitMenor, int bitMayor
 * Salida: determina conjunto en el que se encuentra una direccion en la cache
*/
unsigned long int rangoBits(unsigned long int n, int bitMenor, int bitMayor) {
    int numBits = bitMayor - bitMenor + 1;
    unsigned long int desplazada = n / pow(2, bitMenor);
    unsigned long int resultado = (unsigned long int) desplazada % (unsigned long int) pow(2, numBits);
    return resultado;
}

// Mueve todos los elementos 1 posición hacia la izquierda y coloca nuevo al final (LRU)
/*
 * Accion: insertarLRU
 * Entrada: long int conjunto[], int asoc, long int linea
 * Salida: introduce la linea de la direccion a una cache.
*/
void insertarLRU(long int conjunto[], int asoc, long int linea) {
    for (int i = 0; i < asoc - 1; i++) {
        conjunto[i] = conjunto[i + 1];
    }
    conjunto[asoc - 1] = linea;
}

// Busca una línea en un conjunto
/*
 * funcion: estaEnConjunto
 * Entrada: long int conjunto[], int asoc, long int linea
 * Salida: devuelve -1 si la direccion no esta en un conjunto y otra cosa si, si lo esta. en cuyo caso devuelve donde
*/
int estaEnConjunto(long int conjunto[], int asoc, long int linea) {
    for (int i = 0; i < asoc; i++) {
        if (conjunto[i] == linea)
            return i;
    }
    return -1;
}

// lee la configutacion del fichero
/*
 * Accion: leerConfiguracion
 * Entrada: nada
 * Salida: las variables de la configuracion de la cache
*/
void leerConfiguracion() {
    FILE *f = fopen("config.txt", "r");
    if (f == NULL) {
        printf("Error al abrir config.txt\n");
        exit(1);
    }

    fscanf(f, "%*s %d", &Tcache);
    fscanf(f, "%*s %d", &Tlinea);
    fscanf(f, "%*s %d", &Asociatividad);
    fscanf(f, "%*s %d", &Victim);

    fclose(f);
    if (Tcache % (Tlinea * Asociatividad) != 0) {
        printf("Config incorrecta\n");
        exit(1);
    }
    numConjuntos = Tcache / (Tlinea * Asociatividad);


}

int main() {
    leerConfiguracion();
    for (int i = 0; i < numConjuntos; i++)
        for (int j = 0; j < Asociatividad; j++)
            cache[i][j] = -1;

    for (int i = 0; i < Victim; i++)
        victimCache[i] = -1;

    FILE *f = fopen("traza.txt", "r");
    if (f == NULL) {
        printf("Error al abrir traza.txt\n");
        exit(1);
    }

    unsigned long direccion;
    int fallos = 0, accesos = 0;

    int offsetBits = log2(Tlinea);
    int indexBits = log2(numConjuntos);

    while (fscanf(f, "%lx", &direccion) == 1) {
        accesos++;

        int conjunto = rangoBits(direccion, offsetBits, offsetBits + indexBits - 1);
        long int linea = direccion / Tlinea;

        // Buscar en  CachePpal
        int pos = estaEnConjunto(cache[conjunto], Asociatividad, linea);
        if (pos != -1) {
            // Esta en cache
            for (int i = pos; i < Asociatividad - 1; i++)
                cache[conjunto][i] = cache[conjunto][i + 1];
            cache[conjunto][Asociatividad - 1] = linea;
            //printf("Hit en cache %lx \n", direccion);
        } else {
            // Fallo de cache
            int posVictim = -1;
            bool falloReal = true;

            if (Victim > 0) {
                posVictim = estaEnConjunto(victimCache, Victim, linea);
                if (posVictim != -1) {
                    // en victim cache asi que intercambiar con cachePpal
                    long int lineaEvict = cache[conjunto][0];
                    insertarLRU(cache[conjunto], Asociatividad, linea);
                    for (int i = posVictim; i < Victim - 1; i++)
                        victimCache[i] = victimCache[i + 1];
                    victimCache[Victim - 1] = lineaEvict;
                    falloReal = false;
                    //printf("Hit en victim %lx \n", direccion);
                }
            }



            if (falloReal) {
                // No esta ni en ppal ni en victim asi que fallo real
                //printf("Fallo real en la direccion %lx \n", direccion);
                fallos++;
                long int lineaEvict = cache[conjunto][0];
                insertarLRU(cache[conjunto], Asociatividad, linea);
                // Mover linea quitada a victim cache, si esta
                if (Victim > 0 && lineaEvict != -1) {
                    for (int i = 0; i < Victim - 1; i++)
                        victimCache[i] = victimCache[i + 1];
                    victimCache[Victim - 1] = lineaEvict;
                }
            }
        }
    }

    fclose(f);
    printf("\n\nTcache: %d, Tlinea: %d, Asoc: %d, Victim: %d\n", Tcache, Tlinea, Asociatividad, Victim);
    printf("Num de conjuntos: %d\n", numConjuntos);

    printf("Accesos: %d\n", accesos);
    printf("Fallos: %d\n", fallos);
    printf("Tasa de fallos: %.2f%%\n", (100.0 * fallos) / accesos);

    return 0;
}



