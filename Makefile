# CD Management System Makefile

# Compiler and flags
CC = gcc
CFLAGS = -I.
TARGET = build/cd_management.exe

# Source files
SOURCES = main.c src/cd_manager.c src/ui.c

# Default target
all: build $(TARGET)

# Build the main target
$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

# Clean compiled files
clean:
	rm -f build/*.exe
	rm -f *.o

.PHONY: all clean
