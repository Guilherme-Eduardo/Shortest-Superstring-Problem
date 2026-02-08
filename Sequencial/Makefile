.PHONY = all clean bin

all : bin

bin : shsup

clean:
	rm -rf shsup

shsup: shortest_superstring_matrix.cc
	$(CXX) -std=c++11 -fopenmp -Wall -O3 shortest_superstring_matrix.cc -o shsup
