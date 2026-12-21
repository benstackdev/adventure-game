# Compiler and options
CC := gcc
CFLAGS := -Wall -Wextra -Iinclude -I/opt/homebrew/Cellar/raylib/6.2/include -L/opt/homebrew/Cellar/raylib/6.2/lib -lraylib

# Directories
BLD_DIR := ./build
SRC_DIR := ./src

# Source and build files
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BLD_DIR)/%.o)
EXE := math_interpreter

# Final build step
$(BLD_DIR)/$(EXE): $(OBJ)
	$(CC) $(OBJ) -o $@

# Dependency files
$(BLD_DIR)/%.d: $(SRC_DIR)/%.c
	$(CC) -MM -MF $@ $<

# C files to object files
$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf $(BLD_DIR)/*
