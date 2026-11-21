CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 4lab3pac.out

4lab3pac.out: main.o 4lab3pac.o
	$(CC) $(CFLAGS) main.o 4lab3pac.o -o 4lab3pac.out $(LDLIBS)

main.o: main.c 4lab3pac.h
	$(CC) $(CFLAGS) -c main.c

4lab3pac.o: 4lab3pac.c 4lab3pac.h
	$(CC) $(CFLAGS) -c 4lab3pac.c

clean:
	rm -f *.o 4lab3pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд