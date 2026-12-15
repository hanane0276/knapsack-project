#include "../include/runner_common.h"
#include <algorithm>
#include <vector>

// Fractional Knapsack - Strategy 2: lowest weight first.
// Take the lightest items first, whole while they fit, then the fraction of the next one that fits.
// Time O(n log n) (the sort), space O(n).
ResultFrac greedyWeight(const std::vector<Item>& items, int W) {
    ResultFrac result;
    int n = (int)items.size();
    result.fractions.assign(n, 0.0);      // fractions[i] belongs to items[i] (original order)

    // 1. The positions 0..n-1, sorted by weight, lightest first (equal weights: smaller id first).
    //    We sort positions, not the items, so the fractions stay in the original order.
    std::vector<int> order(n);
    for (int i = 0; i < n; i++) {
        order[i] = i;
    }
    std::sort(order.begin(), order.end(), [&items](int a, int b) {
        if (items[a].weight != items[b].weight) {
            return items[a].weight < items[b].weight;
        }
        return items[a].id < items[b].id;
    });

    // 2. Go through the items in that order while there is room left in the bag.
    long long remaining = W;
    for (int index : order) {
        if (remaining <= 0) {
            break;                                           // the bag is full
        }
        const Item& item = items[index];
        if (item.weight <= remaining) {                      // the whole item fits: take it
            result.fractions[index] = 1.0;
            result.value += item.value;
            remaining -= item.weight;
        } else {                                             // only a part fits: take that part and stop
            double fraction = (double)remaining / item.weight;
            result.fractions[index] = fraction;
            result.value += fraction * item.value;
            remaining = 0;
        }
    }
    return result;                                           // status stays "OK"
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyWeight, "greedy_weight", argc, argv); }