CC = gcc

CFLAGS = -Wall -Wextra -std=c11

TARGET = device-test

SOURCES = \
	src/main.c \
	src/device.c \
	src/ring_buffer.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) -pthread

clean:
	rm -f $(TARGET)