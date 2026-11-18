CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 10lab3pac.out

10lab3pac.out: main.o 10lab3pac.o
	$(CC) $(CFLAGS) main.o 10lab3pac.o -o 10lab3pac.out $(LDLIBS)

main.o: main.c 10lab3pac.h
	$(CC) $(CFLAGS) -c main.c

10lab3pac.o: 10lab3pac.c 10lab3pac.h
	$(CC) $(CFLAGS) -c 10lab3pac.c

clean:
	rm -f *.o 10lab3pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд