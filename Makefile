# CD Management System Makefile

# Compiler and flags
CC = gcc
CFLAGS = -I. -Wall -Wextra -std=c11
TARGET = build/cd_management.exe

# Source files
SOURCES = main.c src/cd_manager.c src/csv_handler.c src/ui/menu.c src/ui/input.c src/ui/album_ui.c src/ui/track_ui.c src/ui/common_ui.c src/ui/csv_ui.c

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
