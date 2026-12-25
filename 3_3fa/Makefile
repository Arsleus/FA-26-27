CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 3lab3pac.out

3lab3pac.out: main.o 3lab3pac.o
	$(CC) $(CFLAGS) main.o 3lab3pac.o -o 3lab3pac.out $(LDLIBS)

main.o: main.c 3lab3pac.h
	$(CC) $(CFLAGS) -c main.c

3lab3pac.o: 3lab3pac.c 3lab3pac.h
	$(CC) $(CFLAGS) -c 3lab3pac.c

clean:
	rm -f *.o 3lab3pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд