.PHONY: all clean run runc compile-commands

PROJECT_NAME   ?= game
BUILD_DIR       = build
OBJ_DIR         = $(BUILD_DIR)/obj

CC              = gcc
CFLAGS          = -std=c11 -Wall -Wextra -Wno-missing-braces
INCLUDE_PATHS   = -I. -I./include
LDFLAGS         = -L./lib
LDLIBS          = -lraylib -lopengl32 -lgdi32 -lwinmm

SRCS    = src/main.c src/estacionamento.c src/hashtable.c src/avl.c
HDRS    = include/estacionamento.h include/hashtable.h include/avl.h
OBJS    = $(SRCS:src/%.c=$(OBJ_DIR)/%.o)
TARGET  = $(BUILD_DIR)/$(PROJECT_NAME).exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.c $(HDRS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c $< -o $@

$(BUILD_DIR):
	@if not exist "$@" mkdir "$@"

$(OBJ_DIR): | $(BUILD_DIR)
	@if not exist "$@" mkdir "$@"

clean:
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"

run: $(TARGET)
	./$(TARGET)

runc: all run

compile-commands:
	-compiledb -f make