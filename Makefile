CC = gcc
CFLAGS = -pthread -Wall
TARGETS = p0 p1

all: $(TARGETS)

p0: p0.c
	$(CC) $(CFLAGS) -o p0 p0.c

p1: p1.c
	$(CC) $(CFLAGS) -o p1 p1.c

clean:
	rm -f $(TARGETS) logs lista_ids.txt

run: all
	./p0

.PHONY: all clean run
