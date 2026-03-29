p_horno.c: p_horno.c colaPrioridades.o
	gcc p_horno.c colaPrioridades.o -o p_horno -Wall

colaPrioridades.o: colaPrioridades.c
	gcc colaPrioridades.c -c -Wall

clean: *.o p_horno
	rm *.o p_horno
