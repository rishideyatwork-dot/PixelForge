# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -std=c11

# Source files
SRC = src/main.c src/core/image.c src/core/io.c src/core/processing.c
HEADERS = src/core/image.h src/core/io.h src/core/processing.h

# Executable location
TARGET = build/pixelforge.exe

# Build the application. Header dependencies ensure changes trigger recompilation.
.PHONY: all run clean
all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Build and run the application
run: $(TARGET)
	./$(TARGET)

# Remove the compiled executable
clean:
	rm -f $(TARGET)
