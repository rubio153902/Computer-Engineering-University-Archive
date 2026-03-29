all: servidor logger cliente

servidor: servidor.c
	gcc servidor.c -o servidor
logger: logger.c
	gcc logger.c -o logger
cliente: cliente.c
	gcc cliente.c -o cliente
clean:
	rm servidor
	rm logger
	rm cliente
	rm *.txt
