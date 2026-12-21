CC = gcc

CFLAGS = -Wall -Wextra -std=c11

SRC = src/main.c src/core/image.c src/core/io.c src/core/processing.c
HEADERS = src/core/image.h src/core/io.h src/core/processing.h

TARGET = build/pixelforge.exe

.PHONY: all run clean
all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
