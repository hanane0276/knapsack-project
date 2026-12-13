#include "../include/runner_common.h"

// STUB - Member 2: replace the function below with the real lowest-weight-first strategy.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
ResultFrac greedyWeight(const std::vector<Item>& items, int W) {
    ResultFrac r;
    r.status = "NOT_IMPLEMENTED";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyWeight, "greedy_weight", argc, argv); }