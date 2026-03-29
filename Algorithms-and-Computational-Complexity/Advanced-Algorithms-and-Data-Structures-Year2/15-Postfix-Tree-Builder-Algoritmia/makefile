opPostFija: opPostFija.c arbolBin.o pilaEnterosDinamica.o
	gcc -Wall arbolBin.o pilaEnterosDinamica.o opPostFija.c -o opPostFija
arbolBin.o: arbolBin.c
	gcc -g -c arbolBin.c
pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

clean: *.o opPostFija
	rm *.o
	rm opPostFija
