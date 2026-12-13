#pragma once
#include <vector>
#include <string>

struct Item { int id; int weight; int value; };   // id starts at 1

struct Result01 {
    long long value = 0;
    std::vector<int> selected;        // chosen item ids
    std::string status = "OK";        // OK, TIMEOUT, OUT_OF_MEMORY
};

struct ResultFrac {
    double value = 0;
    std::vector<double> fractions;    // same order as items, 0 to 1
    std::string status = "OK";
};

// 0/1 Knapsack
Result01 recursiveDFS(const std::vector<Item>& items, int W, double timeLimit);
Result01 iterativeDFS(const std::vector<Item>& items, int W, double timeLimit);
Result01 bfs(const std::vector<Item>& items, int W, double timeLimit);
Result01 dpTopDown(const std::vector<Item>& items, int W, double timeLimit);
Result01 dpBottomUp(const std::vector<Item>& items, int W, double timeLimit);

// Fractional Knapsack
ResultFrac greedyValue(const std::vector<Item>& items, int W);
ResultFrac greedyWeight(const std::vector<Item>& items, int W);
ResultFrac greedyRatio(const std::vector<Item>& items, int W);