CC = g++
CFLAGS = -std=c++11 -Wall -Wextra -I./src -I./grammar -I./utils -I./gui -I./backend/x86_64 -I./backend/wasm
LDFLAGS = -o small-cpp-compiler

SRC = $(wildcard src/*.cpp) $(wildcard src/compiler/*.cpp) $(wildcard src/utils/*.cpp) $(wildcard gui/*.cpp) $(wildcard backend/x86_64/*.cpp) $(wildcard backend/wasm/*.cpp)
OBJ = $(SRC:.cpp=.o)

all: small-cpp-compiler

small-cpp-compiler: $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) small-cpp-compiler

.PHONY: all clean