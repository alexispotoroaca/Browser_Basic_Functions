EXEC = tema2
CC = gcc
CFLAGS = -Wall -std=c17 -O0 -g
SRC = $(wildcard *.c)

build: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

run: build
	./$(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: build run clean
