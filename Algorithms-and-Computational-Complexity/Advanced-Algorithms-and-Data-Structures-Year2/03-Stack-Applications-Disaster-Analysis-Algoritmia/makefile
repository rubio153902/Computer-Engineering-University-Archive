organizaLetras: desastre.c pilaEnterosDinamica.o
	gcc -Wall desastre.c pilaEnterosDinamica.o -o desastre

pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

clean: pilaEnterosDinamica.o desastre
	rm *.o
	rm desastre
