CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall

ALGOS = recursive_dfs iterative_dfs bfs dp_topdown dp_bottomup greedy_value greedy_weight greedy_ratio

ifeq ($(OS),Windows_NT)
    EXE = .exe
    LDFLAGS = -static
else
    EXE =
    LDFLAGS =
endif

BINS = $(addprefix bin/,$(addsuffix $(EXE),$(ALGOS)))

all: $(BINS)

bin/%$(EXE): src/%.cpp include/knapsack.h include/runner_common.h
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

bin/%$(EXE): src/%.c++ include/knapsack.h include/runner_common.h
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -rf bin

.PHONY: all clean