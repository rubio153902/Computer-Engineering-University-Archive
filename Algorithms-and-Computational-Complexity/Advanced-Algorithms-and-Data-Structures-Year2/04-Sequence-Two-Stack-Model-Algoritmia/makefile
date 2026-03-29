organizaLetras: ejecutarSecuenciaEnteros.c pilaEnterosDinamica.o secuenciaEnteros.o
	gcc -Wall ejecutarSecuenciaEnteros.c pilaEnterosDinamica.o secuenciaEnteros.o -o ejecutarSecuenciaEnteros

pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

secuenciaEnteros.o: secuenciaEnteros.c
	gcc -Wall -g -c secuenciaEnteros.c

clean: pilaEnterosDinamica.o ejecutarSecuenciaEnteros
	rm *.o
	rm ejecutarSecuenciaEnteros
