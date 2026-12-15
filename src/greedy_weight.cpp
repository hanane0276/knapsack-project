#include "../include/runner_common.h"
#include <algorithm>
#include <vector>


ResultFrac greedyWeight(const std::vector<Item>& items, int W) {
    ResultFrac result;
    int n = (int)items.size();
    result.fractions.assign(n, 0.0);  

 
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

 
    long long remaining = W;
    for (int index : order) {
        if (remaining <= 0) {
            break; 
        }
        const Item& item = items[index];
        if (item.weight <= remaining) {
            result.fractions[index] = 1.0;
            result.value += item.value;
            remaining -= item.weight;
        } else {
            double fraction = (double)remaining / item.weight;
            result.fractions[index] = fraction;
            result.value += fraction * item.value;
            remaining = 0;
        }
    }
    return result;
}


int main(int argc, char* argv[]) { return runAlgorithmFrac(greedyWeight, "greedy_weight", argc, argv); }