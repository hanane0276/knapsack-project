#include "../include/runner_common.h"

#include <algorithm>
#include <numeric>

// Fractional Knapsack - Strategy 2: lowest weight first.
// Take the lightest items first, whole while they fit, then the fraction of the next one that fits.
// Time O(n log n) (the sort), space O(n).
ResultFrac greedyWeight(const std::vector<Item>& items, int W) {
    int n = (int)items.size();

    ResultFrac result;
    result.fractions.assign(n, 0.0);       // fractions[i] belongs to items[i] (original order)

    // 1. Sort the POSITIONS 0..n-1 by weight, lightest first (ties: smaller id first).
    //    We sort positions, not the items, so the fractions stay in the original order.
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        if (items[a].weight != items[b].weight) return items[a].weight < items[b].weight;
        return items[a].id < items[b].id;
    });

    // 2. Go through the items in that order while there is room left.
    double remaining = W;
    for (int pos : order) {
        if (remaining <= 0) break;                       // the bag is full

        const Item& item = items[pos];
        if (item.weight <= remaining) {                  // the whole item fits: take it
            result.fractions[pos] = 1.0;
            remaining -= item.weight;
            result.value += item.value;
        } else {                                         // only a part fits: take that part and stop
            double fraction = remaining / item.weight;
            result.fractions[pos] = fraction;
            result.value += fraction * item.value;
            remaining = 0;
        }
    }

    return result;                                       // status stays "OK"
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyWeight, "greedy_weight", argc, argv); }