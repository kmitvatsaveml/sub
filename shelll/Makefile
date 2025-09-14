# # Compiler and flags
# CC = gcc
# CFLAGS = -std=c99 -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700
# CFLAGS += -Wall -Wextra -Werror -Wno-unused-parameter -fno-asm -Iinclude
# LDFLAGS =

# # Directories
# SRC_DIR = src
# OBJ_DIR = obj
# BIN_DIR = .

# # Explicitly list all source files to ensure correct linking
# SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/prompt.c $(SRC_DIR)/parser.c \
#        $(SRC_DIR)/intrinsics.c $(SRC_DIR)/executor.c $(SRC_DIR)/jobs.c

# OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# # Executable name
# TARGET = $(BIN_DIR)/shell.out

# # Default target
# all: $(TARGET)

# # Link the executable
# $(TARGET): $(OBJS)
# 	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# # Compile source files into object files
# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
# 	@mkdir -p $(OBJ_DIR)
# 	$(CC) $(CFLAGS) -c $< -o $@

# # Clean up build files
# clean:
# 	rm -rf $(OBJ_DIR) $(TARGET)

# .PHONY: all clean


# Compiler and flags
CC = gcc
CFLAGS = -std=c99 -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700
CFLAGS += -Wall -Wextra -Werror -Wno-unused-parameter -fno-asm -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = .

# Explicitly list all source files to ensure correct linking
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/prompt.c $(SRC_DIR)/parser.c \
       $(SRC_DIR)/intrinsics.c $(SRC_DIR)/executor.c $(SRC_DIR)/jobs.c

OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
TARGET = $(BIN_DIR)/shell.out

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean