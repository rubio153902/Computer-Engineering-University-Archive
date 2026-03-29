all: calculadora.c pilaDeEnteros.o operadores.o simbolos.o pilaDeSimbolos.o expresion.o evaluador.o conversor.o
	gcc -lm calculadora.c pilaDeEnteros.o operadores.o simbolos.o pilaDeSimbolos.o expresion.o evaluador.o conversor.o -o calculadora
	./calculadora
pilaDeEnteros.o: pilaDeEnteros.c
	gcc -c pilaDeEnteros.c 
operadores.o: operadores.c
	gcc -c operadores.c
simbolos.o: simbolos.c
	gcc -c simbolos.c
pilaDeSimbolos.o: pilaDeSimbolos.c
	gcc -c pilaDeSimbolos.c
expresion.o: expresion.c
	gcc -c expresion.c
evaluador.o: evaluador.c
	gcc -c evaluador.c
conversor.o: conversor.c
	gcc -c conversor.c
clean: 
	rm *.o
	rm calculadora
