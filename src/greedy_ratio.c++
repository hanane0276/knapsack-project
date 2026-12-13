#include "../include/runner_common.h"

// STUB - Member 4: replace the function below with the real highest-ratio-first strategy.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
ResultFrac greedyRatio(const std::vector<Item>& items, int W) {
    ResultFrac r;
    r.status = "NOT_IMPLEMENTED";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyRatio, "greedy_ratio", argc, argv); }