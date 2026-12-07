.PHONY: all clean run runc compile-commands test

PROJECT_NAME   ?= game
BUILD_DIR       = build
OBJ_DIR         = $(BUILD_DIR)/obj

CC              = gcc
CFLAGS          = -std=c11 -Wall -Wextra -Wpedantic -Wno-missing-braces -Wconversion -g
INCLUDE_PATHS   = -I. -I./include
LDFLAGS         = -L./lib
LDLIBS          = -lwinmm

SRCS = $(wildcard src/*.c)
HDRS = $(wildcard include/*.h)
OBJS    = $(SRCS:src/%.c=$(OBJ_DIR)/%.o)
TARGET  = $(BUILD_DIR)/$(PROJECT_NAME).exe

# Procura dinamicamente por arquivos .c na pasta tests
TEST_SRCS   = $(wildcard tests/*.c)
TEST_OBJS   = $(TEST_SRCS:tests/%.c=$(OBJ_DIR)/tests/%.o)
TEST_TARGET = $(BUILD_DIR)/tests.exe
LIB_OBJS    = $(filter-out $(OBJ_DIR)/main.o, $(OBJS))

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

# SE a pasta tests existir e tiver arquivos .c, compila os testes:
ifneq ($(strip $(TEST_SRCS)),)
$(OBJ_DIR)/tests: | $(OBJ_DIR)
	@if not exist "$@" mkdir "$@"

$(OBJ_DIR)/tests/%.o: tests/%.c tests/minunit.h tests/test_suites.h $(HDRS) | $(OBJ_DIR)/tests
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c $< -o $@

$(TEST_TARGET): $(TEST_OBJS) $(LIB_OBJS)
	$(CC) $(TEST_OBJS) $(LIB_OBJS) -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)
# SE NAO existir, o comando 'make test' apenas avisa e nao quebra:
else
test:
	@echo "Pasta 'tests' nao encontrada ou vazia. Nenhum teste para executar."
endif