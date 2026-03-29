organizaLetras: ejecutarPilaEnteros.c pilaEnterosDinamica.o
	gcc -Wall ejecutarPilaEnteros.c pilaEnterosDinamica.o -o ejecutarPilaEnteros

pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

clean: pilaEnterosDinamica.o ejecutarPilaEnteros
	rm *.o
	rm ejecutarPilaEnteros
