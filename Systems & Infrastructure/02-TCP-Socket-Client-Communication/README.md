Primero, abrimos una terminal y ponemos a Netcat en modo "escucha" (listen) en un puerto específico (por ejemplo, el 8080):

# -l: listen, -p: port
nc -l -p 8080


2. Ejecutar el Cliente (Terminal B)
En otra terminal, compilamos y ejecutamos tu programa apuntando a localhost (127.0.0.1) y al mismo puerto:

gcc -o cliente_tcp cliente_tcp.c
./cliente_tcp 127.0.0.1 8080 "¡Hola desde mi cliente en C!"
