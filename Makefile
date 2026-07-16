
CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2
SRCS=main.c movies.c
TARGET=prog

all: $(TARGET)

$(TARGET): $(SRCS) movies.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
