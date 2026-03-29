decodificar: decodificar.c colaDobleCaracteres.o pilaEnterosDinamica.o
	gcc -Wall decodificar.c colaDobleCaracteres.o pilaEnterosDinamica.o -o decodificar

colaDobleCaracteres.o: colaDobleCaracteres.c
	gcc -Wall -g -c colaDobleCaracteres.c


pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

clean: colaDobleCaracteres.o pilaEnterosDinamica.o decodificar
	rm *.o
	rm decodificar
