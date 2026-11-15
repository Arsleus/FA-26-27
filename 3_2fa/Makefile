CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 2lab3pac.out

2lab3pac.out: main.o 2lab3pac.o
	$(CC) $(CFLAGS) main.o 2lab3pac.o -o 2lab3pac.out $(LDLIBS)

main.o: main.c 2lab3pac.h
	$(CC) $(CFLAGS) -c main.c

2lab3pac.o: 2lab3pac.c 2lab3pac.h
	$(CC) $(CFLAGS) -c 2lab3pac.c

clean:
	rm -f *.o 2lab3pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд