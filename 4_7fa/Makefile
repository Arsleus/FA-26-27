CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 7lab4pac.out

7lab4pac.out: main.o 7lab4pac.o
	$(CC) $(CFLAGS) main.o 7lab4pac.o -o 7lab4pac.out $(LDLIBS)

main.o: main.c 7lab4pac.h
	$(CC) $(CFLAGS) -c main.c

7lab4pac.o: 7lab4pac.c 7lab4pac.h
	$(CC) $(CFLAGS) -c 7lab4pac.c

clean:
	rm -f *.o 7lab4pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд