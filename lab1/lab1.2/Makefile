.PHONY: all clean run-fork run-clone

all: moj_program fork clone

moj_program: moj_program.c
	gcc moj_program.c -o moj_program

pomiar_czasu.o: pomiar_czasu.c
	gcc -c pomiar_czasu.c -o pomiar_czasu.o

fork: fork.c pomiar_czasu.o
	gcc fork.c pomiar_czasu.o -o fork

clone: clone.c pomiar_czasu.o
	gcc clone.c pomiar_czasu.o -o clone

run-fork: fork
	./fork

run-clone: clone
	./clone

clean:
	rm -rf *.o moj_program fork clone