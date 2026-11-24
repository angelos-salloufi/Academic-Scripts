CC=gcc
CFLAGS= -Wall -ansi -pedantic

all: createdata3.exe createdata6.exe createdata9.exe
	./createdata3.exe
	./createdata6.exe
	./createdata9.exe

data3: createdata3.exe 
	./createdata3.exe

data6: createdata6.exe 
	./createdata6.exe

data9: createdata9.exe 
	./createdata9.exe

createdata3.exe: createdata3.c
	$(CC) $(CFLAGS) createdata3.c -o createdata3.exe

createdata6.exe: createdata6.c
	$(CC) $(CFLAGS) createdata6.c -o createdata6.exe

createdata9.exe: createdata9.c
	$(CC) $(CFLAGS) createdata9.c -o createdata9.exe
		
clean:
	-rm -f data3
	-rm -f data6
	-rm -f data9
	-rm -f *.exe
	-rm -f *.o
	-rm -f *.i
	-rm -f hello	


























