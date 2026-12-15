
#include "../include/runner_common.h"
#include <algorithm>
#include <vector>

ResultFrac greedyValue(const std::vector<Item>& items, int W) {
    ResultFrac result;

    int n = static_cast<int>(items.size());

    result.fractions.assign(n, 0.0);

    if (W <= 0) {
        result.status = "OK";
        return result;
    }

    std::vector<int> order(n);

    for (int i = 0; i < n; i++) {
        order[i] = i;
    }

    // Sort items by value in descending order.
    std::stable_sort(order.begin(), order.end(),
        [&items](int a, int b) {
            if (items[a].value != items[b].value) {
                return items[a].value > items[b].value;
            }
            return items[a].id < items[b].id;
        });

    long long remainingCapacity = W;

    for (int index : order) {
        if (remainingCapacity <= 0) {
            break;
        }

        const Item& item = items[index];

        if (item.weight <= 0) {
            if (item.value > 0) {
                result.fractions[index] = 1.0;
                result.value += item.value;
            }
            continue;
        }

        if (item.value <= 0) {
            continue;
        }

        if (item.weight <= remainingCapacity) {
            result.fractions[index] = 1.0;
            result.value += item.value;
            remainingCapacity -= item.weight;
        }
        else {
            double fraction =
                static_cast<double>(remainingCapacity) / item.weight;

            result.fractions[index] = fraction;
            result.value += fraction * item.value;

            remainingCapacity = 0;
        }
    }

    result.status = "OK";
    return result;
}

int main(int argc, char* argv[]) {
    return runAlgorithmFrac(greedyValue, "greedy_value", argc, argv);
}
