CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -O2 -Iinclude
SRCS     := $(wildcard src/*.cpp)
OBJS     := $(SRCS:src/%.cpp=build/%.o)
BIN      := leftrec

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build:
	mkdir -p build

test: $(BIN)
	./tests/run_tests.sh

clean:
	rm -rf build $(BIN)

.PHONY: all test clean
