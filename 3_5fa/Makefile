CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 5lab3pac.out

5lab3pac.out: main.o 5lab3pac.o
	$(CC) $(CFLAGS) main.o 5lab3pac.o -o 5lab3pac.out $(LDLIBS)

main.o: main.c 5lab3pac.h
	$(CC) $(CFLAGS) -c main.c

5lab3pac.o: 5lab3pac.c 5lab3pac.h
	$(CC) $(CFLAGS) -c 5lab3pac.c

clean:
	rm -f *.o 5lab3pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд