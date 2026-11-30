CC			:= gcc
CFLAGS		?= -std=gnu11 -Wall -Wextra  -Wshadow -g -O0
INC			:= -Iinclude

SRC			:= $(wildcard src/*.c)
OBJ			:= $(patsubst src/%.c,build/%.o,$(SRC))

all:build/myheap

build/%.o:src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS)	$(INC) -c $< -o $@

build/%.o:demo/%.c 
	@mkdir -p build
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

build/test_%:tests/test_%.c $(OBJ)
	@mkdir -p build
	$(CC) $(CFLAGS) $(INC) -Itests $< $(OBJ) -o $@

build/myheap:$(OBJ) build/d1_basic.o 
	$(CC) $^ -o $@

demo: all
	@echo "TODO: d1 -> d5"

test: all
	@echo "TODO: test_align / test_random"

clean:
	rm -rf build

show:
	@echo "CC = $(CC)" 
	@echo "CFLAGS = $(CFLAGS)"
	@echo "INC = $(INC)"
	@echo "SRC = $(SRC)"
	@echo "OBJ = $(OBJ)"

.PHONY:all demo test clean show