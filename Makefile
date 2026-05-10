CC = gcc
CFLAGS = -g -Wall
TARGET = build/brainf-ck

all:
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

clean:
	rm -rf build