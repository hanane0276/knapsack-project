#pragma once
// Shared interface for all 8 algorithms. Do NOT change a signature without telling the whole group.
#include <chrono>
#include <string>
#include <vector>

// One item. id is the dataset's item_index and starts at 1.
struct Item {
    int id;
    int weight;
    int value;   // "profit" column in the CSV files
};

// Result of a 0/1 Knapsack algorithm.
struct Result01 {
    long long value = 0;            // best total value
    std::vector<int> selected;      // ids of the chosen items
    std::string status = "OK";      // OK, TIMEOUT, OUT_OF_MEMORY
};

// Result of a Fractional Knapsack algorithm.
struct ResultFrac {
    double value = 0;               // total value
    std::vector<double> fractions;  // same order as the input items: 0 = not taken, 1 = whole, 0.5 = half
    std::string status = "OK";
};

// Small helper for the time limit.
// Usage inside an algorithm:  Deadline d(timeLimit);  ...  if (d.expired()) { r.status = "TIMEOUT"; return r; }
// Do not call expired() at every single step (it is slow): check it every ~100000 steps.
struct Deadline {
    std::chrono::steady_clock::time_point end;
    explicit Deadline(double seconds)
        : end(std::chrono::steady_clock::now() +
              std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                  std::chrono::duration<double>(seconds))) {}
    bool expired() const { return std::chrono::steady_clock::now() >= end; }
};

// Memory limit in bytes, set by the runner (0 = no limit).
// An algorithm that builds a big table or queue must check it BEFORE allocating:
//     long long bytes = (long long)(n + 1) * (W + 1) * sizeof(int);   // use long long: it can exceed 2 billion!
//     if (tooBig(bytes)) { r.status = "OUT_OF_MEMORY"; return r; }
inline long long& memoryLimitBytes() { static long long limit = 0; return limit; }
inline bool tooBig(long long bytes) { return memoryLimitBytes() > 0 && bytes > memoryLimitBytes(); }

// ---- 0/1 Knapsack (timeLimit in seconds) ----
Result01 recursiveDFS(const std::vector<Item>& items, int W, double timeLimit);
Result01 iterativeDFS(const std::vector<Item>& items, int W, double timeLimit);
Result01 bfs(const std::vector<Item>& items, int W, double timeLimit);
Result01 dpTopDown(const std::vector<Item>& items, int W, double timeLimit);
Result01 dpBottomUp(const std::vector<Item>& items, int W, double timeLimit);

// ---- Fractional Knapsack ----
ResultFrac greedyValue(const std::vector<Item>& items, int W);
ResultFrac greedyWeight(const std::vector<Item>& items, int W);
ResultFrac greedyRatio(const std::vector<Item>& items, int W);