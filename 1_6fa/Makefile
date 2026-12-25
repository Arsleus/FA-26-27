CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 6lab1pac.out

6lab1pac.out: main.o 6lab1pac.o
	$(CC) $(CFLAGS) main.o 6lab1pac.o -o 6lab1pac.out $(LDLIBS)

main.o: main.c 6lab1pac.h
	$(CC) $(CFLAGS) -c main.c

6lab1pac.o: 6lab1pac.c 6lab1pac.h
	$(CC) $(CFLAGS) -c 6lab1pac.c

clean:
	rm -f *.o 6lab1pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд