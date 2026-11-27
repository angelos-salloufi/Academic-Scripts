
all: exec

exec: code.o
	gcc -pthread -Wall -o exec code.o
code.o: code.c code.h
	gcc -pthread -Wall -c code.c
clean:
	rm -f exec code.o
