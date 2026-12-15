#include "../include/runner_common.h"
#include <algorithm>
#include <vector>


// STUB - Member 4: replace the function below with the real highest-ratio-first strategy.
// Keep the function name and parameters exactly as they are in include/knapsack.h.
ResultFrac greedyRatio(const std::vector<Item>& items, int W) {
    ResultFrac r;
    int n = static_cast<int>(items.size());
    r.fractions.assign(n, 0.0);

    if (W <= 0) {
        r.status = "OK";
        return r;
    }

    std::vector<int> order(n);
    for (int i = 0; i < n; i++) {
        order[i] = i;
    }

    std::sort(order.begin(), order.end(), [&items](int a, int b) {
        long long lhs = (long long)items[a].value * items[b].weight;
        long long rhs = (long long)items[b].value * items[a].weight;
        if (lhs != rhs) {
            return lhs > rhs;
        }
        return items[a].id < items[b].id;
    });

    long long remaining = W;
    for (int index : order) {
        if (remaining <= 0) break;
        const Item& item = items[index];

        if (item.weight <= 0) {
            if (item.value > 0) {
                r.fractions[index] = 1.0;
                r.value += item.value;
            }
            continue;
        }
        if (item.value <= 0) continue;

        if (item.weight <= remaining) {
            r.fractions[index] = 1.0;
            r.value += item.value;
            remaining -= item.weight;
        } else {
            double fraction = (double)remaining / item.weight;
            r.fractions[index] = fraction;
            r.value += fraction * item.value;
            remaining = 0;
        }
    }
    r.status = "OK";
    return r;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyRatio, "greedy_ratio", argc, argv); }