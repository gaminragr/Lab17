CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=gnu11
SRC = src/main.c src/arrays.c src/sorts.c src/experiment.c

all: lab17

lab17: $(SRC)
	$(CC) $(CFLAGS) -o lab17 $(SRC)

clean:
	rm -f lab17 results.csv

.PHONY: all clean
