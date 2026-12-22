CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = osh

all: $(TARGET)

$(TARGET): osh.c
	$(CC) $(CFLAGS) osh.c -o $(TARGET)

clean:
	rm -f $(TARGET)
