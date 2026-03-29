all: procsched.c

procsched.c: fragmenta.o
	gcc fragmenta.o procsched.c -g -o procsched
fragmenta.o: fragmenta.c
	gcc -c fragmenta.c -g -Wall
clean:
	rm *.o
	rm procsched
