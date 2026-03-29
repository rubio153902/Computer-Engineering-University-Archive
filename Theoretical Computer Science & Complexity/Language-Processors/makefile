all: scanner
	./scanner $(ARGS)
scanner: flex
	gcc lex.yy.c -o scanner -lfl
flex:
	flex scanner.l
clean:
	rm lex.yy.c scanner
