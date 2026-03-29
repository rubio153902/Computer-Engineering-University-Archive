all: palabras cuenta2

palabras: palabras.c
	gcc -c palabras.c
cuenta2: cuenta2.c
	gcc cuenta2.c palabras.o -o cuenta2
clean:
	rm palabras.o
	rm cuenta2
