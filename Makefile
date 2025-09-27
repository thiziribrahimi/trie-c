
SHELL := cmd
.SHELLFLAGS := /Q /C

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2 -Iinclude
LDFLAGS := -Wl,-subsystem,console -lmingw32

BIN_DIR := bin
SRC_DIR := src

MKDIR_P = if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"
RMDIR_Q = if exist "$(BIN_DIR)" rmdir /S /Q "$(BIN_DIR)"

all: prep demo_matrix demo_hash

prep:
	$(MKDIR_P)

# --- Démo matrice ---
DEMO_MATRIX_OBJS := $(SRC_DIR)\main_demo.c $(SRC_DIR)\trie_matrix.c
$(BIN_DIR)\demo_matrix.exe: $(DEMO_MATRIX_OBJS) include\trie.h | prep
	$(CC) $(CFLAGS) $(DEMO_MATRIX_OBJS) -o $(BIN_DIR)\demo_matrix.exe $(LDFLAGS)
demo_matrix: $(BIN_DIR)\demo_matrix.exe  

# --- Démo hachage ---
DEMO_HASH_OBJS := $(SRC_DIR)\main_demo.c $(SRC_DIR)\trie_hash.c
$(BIN_DIR)\demo_hash.exe: $(DEMO_HASH_OBJS) include\trie.h | prep
	$(CC) $(CFLAGS) $(DEMO_HASH_OBJS) -o $(BIN_DIR)\demo_hash.exe $(LDFLAGS)
demo_hash: $(BIN_DIR)\demo_hash.exe       
clean:
	$(RMDIR_Q)
	-del /Q hello.c hello.exe 2>NUL

.PHONY: all prep clean demo_matrix demo_hash
