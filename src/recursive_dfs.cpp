#include "../include/runner_common.h"


Result01 recursiveDFS(const std::vector<Item>& items, int W, double timeLimit) {
    
     Result01 r;
    Deadline deadline(timeLimit);
    int n = (int)items.size();
    long long best = 0;               
    long long steps = 0;              
    bool timedOut = false;
    std::vector<int> bestSel, current;  

    auto dfs = [&](auto&& self, int i, int cap, long long val) -> void {
        if (timedOut) return;
        if ((++steps & 65535) == 0 && deadline.expired()) {
            timedOut = true;
            return;
        }
        if (i == n) {                              
            if (val > best) { best = val; bestSel = current; }
            return;
        }
        self(self, i + 1, cap, val);                
        if (timedOut) return;
        if (items[i].weight <= cap) {               
            current.push_back(items[i].id);
            self(self, i + 1, cap - items[i].weight, val + items[i].value);
            current.pop_back();                     
        }
    };

    dfs(dfs, 0, W, 0);

    if (timedOut) {
        r.status = "TIMEOUT";
        return r;
    }
    r.value = best;
    r.selected = bestSel;
    return r;                                       

}


int main(int argc, char* argv[]) { return runAlgorithm01(recursiveDFS, "recursive_dfs", argc, argv); }