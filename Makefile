CC      := gcc
CFLAGS  := -std=c11 -O3 -Wall -Wextra -Iinclude
LDFLAGS := -lSDL2 -lSDL2_image -lSDL2_mixer -lm

SRC_DIR := src
OBJ_DIR := build
TARGET  := $(OBJ_DIR)/roguelike

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR)/*
