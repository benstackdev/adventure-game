# Compiler and options
CC := gcc
CFLAGS := -Wall -Wextra -Iinclude -Iraylib/src

LDFLAGS := -lraylib -L. -framework CoreVideo -framework IOKit \
-framework Cocoa -framework GLUT -framework OpenGL -framework QuartzCore

# Directories
BLD_DIR := ./build
SRC_DIR := ./src

# Source and build files
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BLD_DIR)/%.o)
EXE := adventure_game

# Final build step
$(EXE): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

# Dependency files
$(BLD_DIR)/%.d: $(SRC_DIR)/%.c
	$(CC) -MM -MF $@ $<

# C files to object files
$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf $(BLD_DIR)/*
