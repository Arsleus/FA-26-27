CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 7lab2pac.out

7lab2pac.out: main.o 7lab2pac.o
	$(CC) $(CFLAGS) main.o 7lab2pac.o -o 7lab2pac.out $(LDLIBS)

main.o: main.c 7lab2pac.h
	$(CC) $(CFLAGS) -c main.c

7lab2pac.o: 7lab2pac.c 7lab2pac.h
	$(CC) $(CFLAGS) -c 7lab2pac.c

clean:
	rm -f *.o 7lab2pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд