parentesis: parentesis.c pilaEnterosDinamica.o
	gcc -Wall parentesis.c pilaEnterosDinamica.o -o parentesis

pilaEnterosDinamica.o: pilaEnterosDinamica.c
	gcc -Wall -g -c pilaEnterosDinamica.c

clean: pilaEnterosDinamica.o parentesis
	rm *.o
	rm parentesis
