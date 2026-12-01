all: 
	gcc -std=c11 -Wall -Wextra estaciona.c hashtable.c -o programa

run: all
	./programa.exe