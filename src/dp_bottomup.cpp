#include "../include/runner_common.h"
#include <algorithm>
#include <vector>

// STUB - Member 4: replace the function below with the real bottom-up DP.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
Result01 dpBottomUp(const std::vector<Item>& items, int W, double timeLimit) {
    Result01 r;
    int n = static_cast<int>(items.size());

    if (n == 0 || W <= 0) {
        r.status = "OK";
        return r;
    }

    // Check memory limit BEFORE allocating the table:
    // (n + 1) * (W + 1) cells of type long long
    long long cells = (long long)(n + 1) * (W + 1);
    long long bytes = cells * sizeof(long long);
    if (tooBig(bytes)) {
        r.status = "OUT_OF_MEMORY";
        return r;
    }

    Deadline deadline(timeLimit);

    // dp[i][w] = maximum value using the first i items with capacity w
    std::vector<std::vector<long long>> dp(
        n + 1, std::vector<long long>(W + 1, 0)
    );

    // Fill the table bottom-up
    for (int i = 1; i <= n; i++) {
        if (i % 100 == 0 && deadline.expired()) {
            r.status = "TIMEOUT";
            return r;
        }

        const Item& item = items[i - 1];
        for (int w = 1; w <= W; w++) {
            // Option 1: do not take item i
            dp[i][w] = dp[i - 1][w];

            // Option 2: take item i (if it fits)
            if (item.weight <= w) {
                long long candidate = dp[i - 1][w - item.weight] + item.value;
                if (candidate > dp[i][w]) {
                    dp[i][w] = candidate;
                }
            }
        }
    }

    r.value = dp[n][W];

    // Reconstruct the selected items by backtracking
    int w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            // Item i-1 was taken
            r.selected.push_back(items[i - 1].id);
            w -= items[i - 1].weight;
        }
    }
    // The selected list is in reverse order; reverse it for readability
    std::reverse(r.selected.begin(), r.selected.end());

    r.status = "OK";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithm01(dpBottomUp, "dp_bottomup", argc, argv); }