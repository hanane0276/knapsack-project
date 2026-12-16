# Knapsack Problem - Implementation and Experimental Performance Analysis

Project for **Advanced Algorithms and Complexity** (SOFT.ENG-ING3), Computer Science Faculty, USTHB Bab-Ezzouar, 2026/2027.

## Team

| Member | Name | Algorithms | Extra task |
|---|---|---|---|
| Member 1 | _name_ | Recursive DFS, Top-Down DP | Shared format, verification against the reference solutions |
| Member 2 | _name_ | Iterative DFS, Lowest Weight First | Benchmark runner, memory measurement |
| Member 3 | _name_ | BFS, Highest Value First | - |
| Member 4 | _name_ | Bottom-Up DP, Highest Ratio First | Result tables and graphs |

## About the project

We implement and compare algorithms for two variants of the Knapsack Problem, then analyze how theoretical complexity relates to measured performance.

- **0/1 Knapsack:** each item is taken whole or not at all.
  - Exhaustive search: Recursive DFS, Iterative DFS, BFS
  - Dynamic programming: Top-Down (memoization), Bottom-Up (tabulation)
- **Fractional Knapsack:** items can be divided. Three greedy strategies:
  - Highest value first
  - Lowest weight first
  - Highest value-to-weight ratio first

Every algorithm returns the best value and the solution (selected item IDs for 0/1; item IDs and fractions for Fractional).

## Repository structure

```
include/knapsack.h        Shared item structure, result structures and function declarations
include/runner_common.h   Shared benchmark runner code (reads data, times, checks, prints)
src/                      One file per algorithm: the algorithm + a 3-line main
bin/                      Compiled programs from `make` (not committed)
data/datasets/            Benchmark instances provided by the professor
data/reference/           Reference solutions
results/                  One result file per algorithm (8 in total)
graphs/                   Python script and generated graphs
notes/                    Each member's notes: idea, pseudocode, complexity
report/                   LaTeX source of the technical report
Makefile                  Builds the 8 optimized programs into bin/
```

## How each algorithm file works

Each file in `src/` is a complete program:

```cpp
#include "../include/runner_common.h"

Result01 bfs(const std::vector<Item>& items, int W, double timeLimit) {
    // the member's algorithm
}

int main(int argc, char* argv[]) { return runAlgorithm01(bfs, "bfs", argc, argv); }
```

The function name and parameters must stay exactly as declared in `include/knapsack.h`. The `main` line is never changed: it calls the shared runner, so all 8 algorithms are measured in the same way.

Algorithm files (function name, file):

| Algorithm | File | Function |
|---|---|---|
| Recursive DFS | `recursive_dfs.cpp` | `recursiveDFS` |
| Iterative DFS | `iterative_dfs.cpp` | `iterativeDFS` |
| BFS | `bfs.cpp` | `bfs` |
| Top-Down DP | `dp_topdown.cpp` | `dpTopDown` |
| Bottom-Up DP | `dp_bottomup.cpp` | `dpBottomUp` |
| Highest value first | `greedy_value.cpp` | `greedyValue` |
| Lowest weight first | `greedy_weight.cpp` | `greedyWeight` |
| Highest ratio first | `greedy_ratio.cpp` | `greedyRatio` |

Every file starts as a **stub** that returns `NOT_IMPLEMENTED`. Each member replaces only the function of their own algorithm.

## Testing your algorithm (correctness)

Open your file in VS Code and use the Run button (C/C++ Compile & Run), or compile it yourself:

```
g++ -std=c++17 src/bfs.cpp -o bfs
```

With no arguments, the program runs a quick test on the n=10 data (first instance of each family, 1 repetition) and prints the results on the screen. Check that:

- `status` is `OK` and `valid` is `YES` on every line;
- 0/1 algorithms return the same `value` as each other on the same instance.

A program built this way has no optimization, so it prints a warning: **those times are not official and must not be used in the report.**

You can also run one size only, giving the two data files and options:

```
bfs.exe data/datasets/instances_n0010.csv data/datasets/items_n0010.csv --per-family 2 --out results/test.txt
```

Or all sizes at once with `--all` (results saved in `results/<algorithm>_results.txt`).

| Option | Meaning | Default |
|---|---|---|
| `--per-family K` | run only the first K instances of each family (0 = all) | 3 |
| `--time-limit S` | time limit in seconds for one run | 10 |
| `--reps R` | repetitions used to average the time | 3 |
| `--all` | run every size in `data/datasets/` and save `results/<algorithm>_results.txt` | one size |
| `--out FILE` | write the results to FILE instead of the screen. **Always use it for official runs** | screen |
| `--no-stop` | with `--all`: do not stop when a whole size fails | stop |
| `--only ID` | run only the instance with this id (one program launch per instance gives the real peak memory of the whole program, including the call stack: `memory_kb`) | off |
| `--append` | add the lines to the end of the `--out` file instead of replacing it (no second header) | replace |
| `--memory-limit M` | maximum memory in MB that the algorithm may allocate; beyond it the run stops with OUT_OF_MEMORY (0 = no limit) | 2048 |
| `--no-items` | do not print the selected items | print them |

(With no arguments at all the defaults are 1 instance per family and 1 repetition.) Use `--out` instead of `>` in PowerShell: its `>` saves the file in UTF-16.

## Official experiments

The official results are produced **once, by one person, on one laptop**, so all times are comparable. They must come from an **optimized build** (`-O2`; the Run button does not optimize).

For each algorithm, compile it with `-O2` and run it with `--all` **and an explicit `--out` file**. It goes through **every size** found in `data/datasets/` (n = 10, 20, ...) and saves everything in the file you give:

```
g++ -O2 -std=c++17 src/greedy_weight.cpp -o bin/greedy_weight.exe
bin\greedy_weight.exe --all --time-limit 60 --per-family 3 --reps 3 --memory-limit 2048 --out results/greedy_weight_results.txt
```

Run both commands from the project folder (the one that contains `src/` and `data/`), and create the `bin/` and `results/` folders first if they do not exist. Repeat for the 8 algorithms, changing the name in the three places (source file, executable, result file). Or run `make` in the MSYS2 terminal (it builds all 8 into `bin/`), then run all 8 from PowerShell with this loop:

```
foreach ($a in "recursive_dfs","iterative_dfs","bfs","dp_topdown","dp_bottomup","greedy_value","greedy_weight","greedy_ratio") {
    & ".\bin\$a.exe" --all --time-limit 60 --per-family 3 --reps 3 --memory-limit 2048 --out "results/${a}_results.txt"
}
```

Always pass `--out`: on some laptops a run without it exits silently (see *Known issue* below). The result file names must stay `results/<algorithm>_results.txt`, because the graph script reads these eight files.

If every instance of one size fails (TIMEOUT or OUT_OF_MEMORY), the program stops there, because larger sizes will fail too. Use `--no-stop` to continue anyway.

Settings proposed for the official runs (confirm as a team):

- time limit: 60 seconds (`--time-limit 60`), the same for all 8 algorithms
- memory limit: 2048 MB (`--memory-limit 2048`); choose a value clearly below the free RAM of the laptop
- instances per family: 3 (`--per-family 3`)
- repetitions: 3 (`--reps 3`)
- sizes of n: all the sizes in `data/datasets/`
- laptop: _processor, RAM, Windows 11, g++ version, flags `-O2 -std=c++17`_

## Protecting the computer

The time limit protects the processor, not the memory. BFS (a queue that can double at every item) and DP (a table of n x W cells) can need many GB. So the runner counts every allocation the algorithm makes and applies a **memory limit** (default 2048 MB, `--memory-limit`): when an algorithm asks for more, the request fails and the result is recorded as `OUT_OF_MEMORY`, instead of filling the RAM. The same counting gives the `heap_kb` column. The runner also asks the operating system for the same limit as a second layer (if that fails, the program prints a note and continues with its own limit).

Rules for the algorithm owners (BFS, Top-Down DP, Bottom-Up DP, and the DFS versions if they store big structures):

- Compute the size of a big table or queue with `long long` (for example `(long long)(n + 1) * (W + 1)`), because it can exceed 2 billion.
- Before allocating it, check `if (tooBig(bytes)) { result.status = "OUT_OF_MEMORY"; return result; }` (`tooBig` is in `include/knapsack.h`).
- Keep checking the time limit with `Deadline`.

While an official run is going, you can watch the memory in Task Manager; press Ctrl+C in the terminal to stop it.

A timeout only affects that one run: the program records TIMEOUT and goes on to the next instance. The stop rule above applies only when every instance of a size failed.

Optional documentation run for the exhaustive algorithms, to show TIMEOUT on the larger sizes too (1 instance per family, shorter limit, no stopping):

```
bin\bfs.exe --all --no-stop --per-family 1 --time-limit 10 --out results\bfs_big_timeouts.txt
```

Each size is an independent random dataset (the n = 10 items are not the first items of n = 20), so compare sizes within the same family.

## Known issue: silent exit

On one team laptop, running a program **without `--out`** (or with no arguments) printed nothing and returned to the prompt; the exit code was `-1073740940` (`0xC0000374`, Windows heap corruption). The same commands work on the other laptops, and runs with `--out` work. The exact cause was not identified. If you see the same behavior:

- add `--out results/<algorithm>_results.txt` to the command;
- check the exit code with `$LASTEXITCODE` in PowerShell;
- do the official runs on a laptop where the programs run normally, and write that laptop, the g++ version and the flags in the report (Experimental Setup).

## Data format

Each benchmark size has two CSV files:

- `instances_nXXXX.csv`: `instance_id, family, n, replicate, capacity`
- `items_nXXXX.csv`: `instance_id, item_index, weight, profit`

Item indices start at **1**. The items of one instance appear consecutively in the items file. Files for sizes n >= 1000 are too large for GitHub and are not committed: download them from _link_ and put them in `data/datasets/`.

## Result format

One line per instance, same format for every algorithm, separated by `|`:

```
instance|family|n|W|time_ms|value|heap_kb|memory_kb|status|valid|selected_items
```

- `status` is `OK`, `TIMEOUT`, `OUT_OF_MEMORY` or `NOT_IMPLEMENTED`. When it is not `OK`, `time_ms` and `value` are left empty: times are never estimated.
- `valid` is `YES` when the selected items add up to the reported value and fit in the capacity, `NO` otherwise.
- `selected_items`: item ids separated by `;` for 0/1; `id:fraction` for Fractional (only items with a fraction above 0).
- `time_ms` is the average over the repetitions. The three Fractional (greedy) algorithms take only microseconds per call, so each repetition times a batch of calls and divides by the batch size; the 0/1 algorithms are timed on a single call.
- `heap_kb` is the **peak memory that the algorithm allocated while running this instance** (vectors, queues, tables, ...), counted for each instance separately and not including the instance itself. Use this column to compare algorithms. It does not include the call stack used by recursion.
- `memory_kb` is the peak memory of the whole program **so far** (it never decreases and includes the program's own baseline), so it is only a rough check; it also shows the call stack of recursive algorithms.

## Conventions

- All code is C++17.
- Item IDs start at 1 everywhere.
- Weights, values and capacity are `int`; total values are `long long`.
- Greedy ties are broken by the smaller item ID.
- Exhaustive and DP algorithms check the time limit with `Deadline` (see `knapsack.h`) and return `TIMEOUT`.

## Workflow

- Each member works on a separate branch and merges into `main` with a pull request once the code compiles and passes its tests.
- Each member edits only their own algorithm files.
- Large dataset files are not committed (see `.gitignore`).