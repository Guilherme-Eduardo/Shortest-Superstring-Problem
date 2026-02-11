.PHONY: all clean bin

CXX = g++
CXXFLAGS = -std=c++11 -O3 -Wall -fopenmp -foffload=nvptx-none

all: bin

bin: shsup

clean:
	rm -rf shsup

shsup: shortest_superstring_matrix.cc
	$(CXX) $(CXXFLAGS) $< -o $@
