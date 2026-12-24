CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 10lab2pac.out

10lab2pac.out: main.o 10lab2pac.o
	$(CC) $(CFLAGS) main.o 10lab2pac.o -o 10lab2pac.out $(LDLIBS)

main.o: main.c 10lab2pac.h
	$(CC) $(CFLAGS) -c main.c

10lab2pac.o: 10lab2pac.c 10lab2pac.h
	$(CC) $(CFLAGS) -c 10lab2pac.c

clean:
	rm -f *.o 10lab2pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд