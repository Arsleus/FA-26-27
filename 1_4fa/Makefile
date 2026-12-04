CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 4lab1pac.out

4lab1pac.out: main.o 4lab1pac.o
	$(CC) $(CFLAGS) main.o 4lab1pac.o -o 4lab1pac.out $(LDLIBS)

main.o: main.c 4lab1pac.h
	$(CC) $(CFLAGS) -c main.c

4lab1pac.o: 4lab1pac.c 4lab1pac.h
	$(CC) $(CFLAGS) -c 4lab1pac.c

clean:
	rm -f *.o 4lab1pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд