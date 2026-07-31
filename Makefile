server: server.o getMethod.o
	gcc -o server server.o getMethod.o

server.o: server.c
	gcc -c server.c

getMethod.o: getMethod.c
	gcc -c getMethod.c

clean:
	rm -f *.o server
