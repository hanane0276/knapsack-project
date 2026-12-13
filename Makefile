CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Iinclude

SRC = $(wildcard src/*.cpp)

runner: $(SRC) include/knapsack.h
	$(CXX) $(CXXFLAGS) $(SRC) -o runner

clean:
	rm -f runner

.PHONY: clean