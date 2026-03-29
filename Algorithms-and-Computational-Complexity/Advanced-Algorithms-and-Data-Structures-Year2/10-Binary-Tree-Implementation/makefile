ejecutarArbolBin: ejecutarArbolBin.c arbolBin.o
	gcc -Wall arbolBin.o  ejecutarArbolBin.c -o ejecutarArbolBin
arbolBin.o: arbolBin.c
	gcc -g -c arbolBin.c


clean: *.o ejecutarArbolBin
	rm *.o
	rm ejecutarArbolBin
