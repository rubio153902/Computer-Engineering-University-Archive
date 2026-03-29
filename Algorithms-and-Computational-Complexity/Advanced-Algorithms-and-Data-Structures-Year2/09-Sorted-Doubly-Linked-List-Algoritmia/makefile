ejecutarListaOrdenadaEnteros: ejecutarListaOrdenadaEnteros.c listaOrdenadaEnteros.o
	gcc -Wall ejecutarListaOrdenadaEnteros.c listaOrdenadaEnteros.o -o ejecutarListaOrdenadaEnteros

listaOrdenadaEnteros.o: listaOrdenadaEnteros.c
	gcc -Wall -g -c listaOrdenadaEnteros.c

clean: listaOrdenadaEnteros.o ejecutarListaOrdenadaEnteros
	rm *.o
	rm ejecutarListaOrdenadaEnteros
