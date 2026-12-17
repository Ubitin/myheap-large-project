CC			:= gcc
CFLAGS		?= -std=gnu11 -Wall -Wextra  -Wshadow -g -O0
INC			:= -Iinclude
CXX         := g++

SRC			:= $(wildcard src/*.c)
OBJ			:= $(patsubst src/%.c,build/%.o,$(SRC))
GUARD       := $(wildcard guard/*.c)
SEG         := $(patsubst guard/%.c,build/%.o,$(GUARD))
DIFF_SRC    := $(wildcard tests/diff/*.c)
DIFF_BIN    := $(patsubst tests/diff/%.c,build/diff/%,$(DIFF_SRC))

# GUI target
IMGUI_DIR   := third_party/imgui
GUI_SRC     := $(wildcard gui/*.cpp) \
			   $(IMGUI_DIR)/imgui.cpp\
			   $(IMGUI_DIR)/imgui_draw.cpp\
			   $(IMGUI_DIR)/imgui_tables.cpp\
			   $(IMGUI_DIR)/imgui_widgets.cpp\
			   $(IMGUI_DIR)/imgui_demo.cpp\
			   $(IMGUI_DIR)/backends/imgui_impl_glfw.cpp\
			   $(IMGUI_DIR)/backends/imgui_impl_opengl3.cpp

GUI_FLAGS   := -std=c++17 -O2 -Wall -Iinclude -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends\
                -I$(IMGUI_DIR)/examples/libs/glfw/include

all:build/myheap

build/%.o:src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS)	$(INC) -c $< -o $@

build/%.o:demo/%.c 
	@mkdir -p build
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

build/%.o:guard/%.c
	@mkdir -p build
	$(CC) $(CFALGS) $(INC) -c $< -o $@

build/test_%:tests/test_%.c $(OBJ)
	@mkdir -p build
	$(CC) $(CFLAGS) $(INC) -Itests $< $(OBJ) -o $@

build/myheap:$(OBJ) $(SEG) build/d4_overflow.o
	$(CC) $^ -o $@

build/myheap-gui:$(OBJ) $(GUI_SRC)
	@mkdir -p build
	$(CXX) $(GUI_FLAGS) $(GUI_SRC) $(OBJ) -o $@ -lglfw -lGL -ldl -lpthread

build/diff/%:tests/diff/%.c
	@mkdir -p build/diff
	$(CC) $(CFLAGS) $< -o $@

preload:$(SRC) preload/preload.c
	@mkdir -p build
	$(CC) $(CFALGS) -shared -fPIC $(INC) preload/preload.c $(SRC) -o build/libmyheap.so

demo: all
	@echo "TODO: d1 -> d5"

test: all
	@echo "TODO: test_align / test_random"

gui: build/myheap-gui
	./build/myheap-gui

diff:$(DIFF_BIN) preload
	@chmod +x ./tests/run_diff.sh
	./tests/run_diff.sh

clean:
	rm -rf build

show:
	@echo "CC = $(CC)" 
	@echo "CXX = $(CXX)"
	@echo "CFLAGS = $(CFLAGS)"
	@echo "INC = $(INC)"
	@echo "SRC = $(SRC)"
	@echo "OBJ = $(OBJ)"
	@echo "IMGUI_DIR = $(IMGUI_DIR)"
	@echo "GUI_SRC = $(GUI_SRC)"
	@echo "GUI_FLAGS = $(GUI_FLAGS)"
	@echo "SEG = $(SEG)"
	@echo "GUARD = $(GUARD)"
	@echo "DIFF_SRC = $(DIFF_SRC)"
	@echo "DIFF_BIN = $(DIFF_BIN)"

.PHONY:all demo test clean show gui preload diff