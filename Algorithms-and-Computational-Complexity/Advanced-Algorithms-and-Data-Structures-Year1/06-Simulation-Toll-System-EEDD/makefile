all: simPeaje.c reloj.o ruleta.o colaDeEnteros.o cabinas.o peajes.o controles.o   
	gcc simPeaje.c reloj.o ruleta.o colaDeEnteros.o cabinas.o peajes.o controles.o -o simPeaje -lm
	./simPeaje
reloj.o: reloj.c
	gcc -c reloj.c 
ruleta.o: ruleta.c
	gcc -c ruleta.c 
colaDeEnteros.o: colaDeEnteros.c
	gcc -c colaDeEnteros.c
cabinas.o: cabinas.c
	gcc -c cabinas.c
peajes.o: peajes.c
	gcc -c peajes.c
controles.o: controles.c
	gcc -c controles.c
clean:
	rm *.o
	rm simPeaje
