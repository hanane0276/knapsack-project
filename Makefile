CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Iinclude

SRC = $(wildcard src/*.c++)

ifeq ($(OS),Windows_NT)
    TARGET = runner.exe
    LDFLAGS = -Wl,--stack,268435456
    LDLIBS = -lpsapi
else
    TARGET = runner
    LDFLAGS =
    LDLIBS =
endif

$(TARGET): $(SRC) include/knapsack.h
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: clean