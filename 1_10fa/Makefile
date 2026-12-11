CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 10lab1pac.out

10lab1pac.out: main.o 10lab1pac.o
	$(CC) $(CFLAGS) main.o 10lab1pac.o -o 10lab1pac.out $(LDLIBS)

main.o: main.c 10lab1pac.h
	$(CC) $(CFLAGS) -c main.c

10lab1pac.o: 10lab1pac.c 10lab1pac.h
	$(CC) $(CFLAGS) -c 10lab1pac.c

clean:
	rm -f *.o 10lab1pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд