organizaLetras: ejecutarColaEnteros.c colaEnteros.o
	gcc -Wall ejecutarColaEnteros.c colaEnteros.o -o ejecutarColaEnteros

colaEnteros.o: colaEnteros.c
	gcc -Wall -g -c colaEnteros.c

clean: colaEnteros.o ejecutarColaEnteros
	rm *.o
	rm ejecutarColaEnteros
