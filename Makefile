# Build LibraMS with a MinGW/MSYS2 GCC toolchain on Windows.
# The canonical build is the Visual Studio solution in msvc/; this Makefile is
# a lightweight alternative for command-line builds.

CC      ?= gcc
CFLAGS  ?= -O2 -Wall
SRC     := $(wildcard src/*.c)
BIN     := librams.exe

$(BIN): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

clean:
	rm -f $(BIN) Record.dat test.dat

.PHONY: clean
