# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic

# Targets
TARGET1 = nfl_scores
TARGET2 = temperature_converter

# Sources (with proper escaping for spaces)
SOURCES1 = problem1.c
SOURCES2 = problem2.c

# Default target
all: $(TARGET1) $(TARGET2)

# Build NFL score calculator
$(TARGET1): $(SOURCES1)
	$(CC) $(CFLAGS) -o $(TARGET1) $(SOURCES1)

# Build temperature converter (note the escaping for spaces)
$(TARGET2): $(SOURCES2)
	$(CC) $(CFLAGS) -o $(TARGET2) $(SOURCES2)

# Clean build artifacts
clean:
	rm -f $(TARGET1) $(TARGET2) *.o

# Run NFL score calculator
run_nfl: $(TARGET1)
	./$(TARGET1)

# Run temperature converter
run_temp: $(TARGET2)
	./$(TARGET2)

# Run both programs
run: run_nfl run_temp

# Phony targets
.PHONY: all clean run_nfl run_temp run