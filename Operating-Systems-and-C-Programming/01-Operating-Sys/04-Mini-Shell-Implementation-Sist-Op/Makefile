all: minishell test fragmenta.o
	./minishell
minishell: minishell.c fragmenta.o
	gcc minishell.c fragmenta.o -g -o minishell
fragmenta.o: fragmenta.c
	gcc -c fragmenta.c -g
test: fragmenta_test.c fragmenta.o
	gcc fragmenta_test.c fragmenta.o -g -o fragmenta_test
clean:
	rm *.o
	rm fragmenta_test
	rm minishell
