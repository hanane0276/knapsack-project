#include "../include/runner_common.h"


Result01 dpTopDown(const std::vector<Item>& items, int W, double timeLimit) {
   Result01 r;
    int n = (int)items.size();

    
    long long cells = (long long)(n + 1) * (W + 1);
    long long bytes = cells * (long long)sizeof(long long);
    if (tooBig(bytes)) {
        r.status = "OUT_OF_MEMORY";
        return r;
    }

    Deadline deadline(timeLimit);
    std::vector<long long> memo;
    try {
        memo.assign((size_t)cells, -1);            
    } catch (const std::bad_alloc&) {
        r.status = "OUT_OF_MEMORY";
        return r;
    }
    long long steps = 0;
    bool timedOut = false;
    auto cell = [&](int i, int c) -> long long& { return memo[(size_t)i * (W + 1) + c]; };

    auto solve = [&](auto&& self, int i, int c) -> long long {
        if (timedOut) return 0;
        if (i == n) return 0;                  
        long long& m = cell(i, c);
        if (m != -1) return m;                      
        if ((++steps & 65535) == 0 && deadline.expired()) {
            timedOut = true;
            return 0;
        }
        long long bestHere = self(self, i + 1, c);  
        if (items[i].weight <= c) {                 
            long long take = items[i].value + self(self, i + 1, c - items[i].weight);
            if (take > bestHere) bestHere = take;
        }
        if (timedOut) return 0;                    
        cell(i, c) = bestHere;                      
        return bestHere;
    };

    long long answer = solve(solve, 0, W);
    if (timedOut) {
        r.status = "TIMEOUT";
        return r;
    }
    r.value = answer;

    
    int c = W;
    for (int i = 0; i < n; i++) {
        long long here = solve(solve, i, c);
        long long skip = solve(solve, i + 1, c);
        if (here != skip) {
            r.selected.push_back(items[i].id);
            c -= items[i].weight;
        }
    }
    return r;                                       
}


int main(int argc, char* argv[]) { return runAlgorithm01(dpTopDown, "dp_topdown", argc, argv); }