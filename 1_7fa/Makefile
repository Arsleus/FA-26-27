CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 7lab1pac.out

7lab1pac.out: main.o 7lab1pac.o
	$(CC) $(CFLAGS) main.o 7lab1pac.o -o 7lab1pac.out $(LDLIBS)

main.o: main.c 7lab1pac.h
	$(CC) $(CFLAGS) -c main.c

7lab1pac.o: 7lab1pac.c 7lab1pac.h
	$(CC) $(CFLAGS) -c 7lab1pac.c

clean:
	rm -f *.o 7lab1pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд