CC = gcc

CFLAGS = -Wall -Wextra -g

all: test benchmark

test: test.c my_malloc.c my_malloc.h
	$(CC) $(CFLAGS) test.c my_malloc.c -o test

benchmark: benchmark.c my_malloc.c my_malloc.h
	$(CC) $(CFLAGS) benchmark.c my_malloc.c -o benchmark

run: test
	./test

bench: benchmark
	./benchmark

valgrind: test
	valgrind --leak-check=full --show-leak-kinds=all ./test

valgrind-bench: benchmark
	valgrind --leak-check=full --show-leak-kinds=all ./benchmark

clean:
	rm -f test benchmark