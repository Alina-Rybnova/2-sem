CC = gcc
CFLAGS = -Wall -O2
LDFLAGS = -lm

all: program

program: Tankers_quest.c lodepng.c
	$(CC) $(CFLAGS) Tankers_quest.c lodepng.c -o program $(LDFLAGS)

run: program
	./program