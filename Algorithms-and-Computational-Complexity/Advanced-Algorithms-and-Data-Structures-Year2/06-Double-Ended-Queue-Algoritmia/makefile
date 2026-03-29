ejecutarColaDobleCaracteres: ejecutarColaDobleCaracteres.c colaDobleCaracteres.o
	gcc -Wall ejecutarColaDobleCaracteres.c colaDobleCaracteres.o -o ejecutarColaDobleCaracteres

colaDobleCaracteres.o: colaDobleCaracteres.c
	gcc -Wall -g -c colaDobleCaracteres.c

clean: colaDobleCaracteres.o ejecutarColaDobleCaracteres
	rm *.o
	rm ejecutarColaDobleCaracteres
