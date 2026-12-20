# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -std=c11

# Source files
SRC = src/main.c src/core/image.c src/core/io.c src/core/processing.c

# Executable location
TARGET = build/pixelforge.exe

# Compile project
all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Compile and run
run: all
	./$(TARGET)

# Remove executable
clean:
	rm -f $(TARGET)

.PHONY: all run clean