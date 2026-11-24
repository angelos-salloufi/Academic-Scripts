CC = gcc
CFLAGS = -Wall -ansi -pedantic -g

all: list.exe hash.exe

list.exe: src/testsymtab.o src/symtablelist.o
	$(CC) $(CFLAGS) $^ -o $@

hash.exe: src/testsymtab.o src/symtablehash.o
	$(CC) $(CFLAGS) $^ -o $@

testsymtab.o: src/testsymtab.c src/symtable.h
	$(CC) $(CFLAGS) -c src/testsymtab.c

symtablelist.o: src/symtablelist.c src/symtable.h
	$(CC) $(CFLAGS) -c src/symtablelist.c

symtablehash.o: src/symtablehash.c src/symtable.h
	$(CC) $(CFLAGS) -c src/symtablehash.c

clean:
	-rm -f *.exe ./src/*.o
