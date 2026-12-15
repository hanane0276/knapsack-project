
#include "../include/runner_common.h"
#include <queue>
#include <vector>
#include <chrono>

Result01 bfs(const std::vector<Item>& items, int W, double timeLimit) {
    Result01 result;

    struct Node {
        int level;
        long long weight;
        long long value;
        std::vector<int> selected;
    };

    using Clock = std::chrono::steady_clock;

    auto start = Clock::now();
    auto deadline = start + std::chrono::duration<double>(timeLimit);

    std::queue<Node> q;

    Node root;
    root.level = 0;
    root.weight = 0;
    root.value = 0;

    q.push(root);

    long long memoryUsed = sizeof(Node);

    while (!q.empty()) {

        if (Clock::now() >= deadline) {
            result.status = "TIMEOUT";
            return result;
        }

        Node current = std::move(q.front());
        q.pop();

        long long currentMemory =
            sizeof(Node) +
            static_cast<long long>(current.selected.size()) * sizeof(int);

        memoryUsed -= currentMemory;

        if (current.value > result.value) {
            result.value = current.value;
            result.selected = current.selected;
        }

        if (current.level >= static_cast<int>(items.size())) {
            continue;
        }

        const Item& item = items[current.level];

        Node exclude;
        exclude.level = current.level + 1;
        exclude.weight = current.weight;
        exclude.value = current.value;
        exclude.selected = current.selected;

        long long excludeMemory =
            sizeof(Node) +
            static_cast<long long>(exclude.selected.size()) * sizeof(int);

        if (tooBig(memoryUsed + excludeMemory)) {
            result.status = "OUT_OF_MEMORY";
            return result;
        }

        q.push(std::move(exclude));
        memoryUsed += excludeMemory;

        long long newWeight = current.weight + item.weight;

        if (newWeight <= W) {

            Node include;
            include.level = current.level + 1;
            include.weight = newWeight;
            include.value = current.value + item.value;
            include.selected = current.selected;
            include.selected.push_back(item.id);

            long long includeMemory =
                sizeof(Node) +
                static_cast<long long>(include.selected.size()) * sizeof(int);

            if (tooBig(memoryUsed + includeMemory)) {
                result.status = "OUT_OF_MEMORY";
                return result;
            }

            q.push(std::move(include));
            memoryUsed += includeMemory;
        }
    }

    result.status = "OK";
    return result;
}

int main(int argc, char* argv[]) {
    return runAlgorithm01(bfs, "bfs", argc, argv);
}
