CC = gcc
CFLAGS = -std=c99 -g -Wall -Wextra -Wconversion -Wsign-conversion
LDLIBS = -lm

all: 5lab1pac.out

5lab1pac.out: main.o 5lab1pac.o
	$(CC) $(CFLAGS) main.o 5lab1pac.o -o 5lab1pac.out $(LDLIBS)

main.o: main.c 5lab1pac.h
	$(CC) $(CFLAGS) -c main.c

5lab1pac.o: 5lab1pac.c 5lab1pac.h
	$(CC) $(CFLAGS) -c 5lab1pac.c

clean:
	rm -f *.o 5lab1pac.out

# valgrind --leak-check=full --show-leak-kinds=all и потом ./......out и тд