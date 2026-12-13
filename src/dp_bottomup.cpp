#include "../include/runner_common.h"

// STUB - Member 4: replace the function below with the real bottom-up DP.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
Result01 dpBottomUp(const std::vector<Item>& items, int W, double timeLimit) {
    Result01 r;
    r.status = "NOT_IMPLEMENTED";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithm01(dpBottomUp, "dp_bottomup", argc, argv); }