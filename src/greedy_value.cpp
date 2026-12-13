#include "../include/runner_common.h"

// STUB - Member 3: replace the function below with the real highest-value-first strategy.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
ResultFrac greedyValue(const std::vector<Item>& items, int W) {
    ResultFrac r;
    r.status = "NOT_IMPLEMENTED";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyValue, "greedy_value", argc, argv); }