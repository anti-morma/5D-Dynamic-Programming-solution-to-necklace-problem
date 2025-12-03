# Compiler settings - Can be customized.
CC = gcc
CFLAGS = -Wall -Wextra -O3 -std=c99

# Target executable name
TARGET = necklace

# Source files
SRC = necklace.c

# Build rules
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
