#include "../include/runner_common.h"

// 0/1 Knapsack - Iterative DFS (exhaustive search with our own stack instead of recursion).
// For each item we choose: skip it, or take it (only if it fits). We visit every possible
// sequence of choices, depth first, and keep the best one.
// Time O(2^n), space O(n).

// One waiting state of the search.
struct State {
    int next;           // the next item to decide
    long long weight;   // weight in the bag so far
    long long value;    // value in the bag so far
    int took;           // did the last decision take its item? (1 = yes, 0 = no)
};

Result01 iterativeDFS(const std::vector<Item>& items, int W, double timeLimit) {
    int n = (int)items.size();
    Result01 result;
    Deadline deadline(timeLimit);

    std::vector<int> path(n, 0);       // path[k] = 1 if item k is taken on the path we are exploring now
    std::vector<int> bestPath(n, 0);   // the path of the best solution found so far
    long long bestValue = 0;           // the best value found so far (taking nothing is worth 0)

    std::vector<State> stack;
    stack.push_back({0, 0, 0, 0});     // start: no item decided, empty bag

    long long steps = 0;
    while (!stack.empty()) {
        steps++;
        if (steps % 100000 == 0 && deadline.expired()) {   // look at the clock from time to time
            result.status = "TIMEOUT";
            return result;
        }

        State s = stack.back();        // take the top state
        stack.pop_back();

        if (s.next > 0) {
            path[s.next - 1] = s.took; // remember the last decision
        }

        if (s.next == n) {             // all items decided: this is a complete solution
            if (s.value > bestValue) {
                bestValue = s.value;
                bestPath = path;
            }
            continue;
        }

        // Add the two choices for item s.next. The last one added is the first one explored.
        stack.push_back({s.next + 1, s.weight, s.value, 0});                 // skip the item
        if (s.weight + items[s.next].weight <= W) {                          // take the item, if it fits
            stack.push_back({s.next + 1, s.weight + items[s.next].weight, s.value + items[s.next].value, 1});
        }
    }

    result.value = bestValue;
    for (int k = 0; k < n; k++) {
        if (bestPath[k] == 1) {
            result.selected.push_back(items[k].id);
        }
    }
    return result;
}

// Do not change main: it runs the shared benchmark runner.
int main(int argc, char* argv[]) { return runAlgorithm01(iterativeDFS, "iterative_dfs", argc, argv); }