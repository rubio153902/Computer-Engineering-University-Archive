armarArbol: armarArbol.c arbolBin.o
	gcc -Wall arbolBin.o armarArbol.c -o armarArbol
arbolBin.o: arbolBin.c
	gcc -g -c arbolBin.c

clean: *.o armarArbol
	rm *.o
	rm armarArbol
