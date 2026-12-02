.PHONY: all clean run runc compile-commands update-db add-headers

PROJECT_NAME   ?= game
BUILD_DIR       = build
OBJ_DIR         = $(BUILD_DIR)/obj

PYTHON ?= python

CC              = gcc
CFLAGS          = -std=c11 -Wall -Wextra -Wno-missing-braces
INCLUDE_PATHS   = -I. -I./include -I./src
LDFLAGS         = -L./lib
LDLIBS          = -lraylib -lopengl32 -lgdi32 -lwinmm

SRCS    = src/main.c src/hashtable.c src/avl.c
HDRS    = src/hashtable.h src/avl.h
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

# compiladb regenera o JSON; depois headers enriquece — nessa ordem
compile-commands: add-headers

update-db:
	-compiledb -f make

#QUE BAGULHO CONFUSO SÓ IA PARA FAZER ISSO MESMO
add-headers: update-db
	@$(PYTHON) -c "import json, os; \
	db = json.load(open('compile_commands.json')); \
	new = list(db); \
	[new.append({ \
	    'directory': e['directory'], \
	    'file': os.path.splitext(e['file'])[0] + '.h', \
	    'arguments': [a for a in e['arguments'] \
	                  if a not in ('-c', '-o') and not a.endswith('.o')] \
	                 + ['-xc', '-fsyntax-only', \
	                    os.path.splitext(e['file'])[0] + '.h'] \
	}) \
	 for e in db if e['file'].endswith('.c') \
	 and os.path.exists(os.path.splitext(e['file'])[0] + '.h')]; \
	json.dump(new, open('compile_commands.json', 'w'), indent=2); \
	print(f'{len(new)} entradas (incluindo headers)')"