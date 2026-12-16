**Highest Value First**

**FRACTIONAL KNAPSACK PROBLEM**

|  |
| --- |

Programming language: C++17  |  Build environment: g++ on Windows

**01  |  SCOPE AND INTEGRATION**

# Responsibilities and Project Context

*This section documents the algorithm implemented in this report and how it connects to the shared benchmark framework.*

## 1.1 Project objective

The team project studies algorithmic approaches to the Knapsack Problem and compares their correctness and experimental performance. The problem is to select items under a capacity constraint while maximizing the total profit (value). The project includes both the 0/1 variant and the Fractional variant, which have different decision rules.

## 1.2 Assigned responsibilities

| Algorithm | Problem variant | Decision rule | Source file |
| --- | --- | --- | --- |
| Highest Value First | Fractional Knapsack | Process items in descending order of value; a final item may be partially selected. | src/greedy_value.cpp |

## 1.3 Shared software interface

The source file includes the shared header runner_common.h. It keeps the exact function signature declared in include/knapsack.h and provides a small main() that delegates execution to the common runner.

| // Fractional runner<br>int main(int argc, char* argv[]) {<br>    return runAlgorithmFrac(greedyValue, "greedy_value", argc, argv);<br>} |
| --- |

The shared runner loads the CSV instances, measures execution time and memory, repeats runs according to its settings, and validates returned solutions. The algorithm implementation therefore focuses on solving the assigned problem while respecting the agreed interface.

## 1.4 Input and output conventions

- Each item contains an identifier, a weight, and a value. The item identifier is preserved in the 0/1 selected-item list.

- Highest Value First returns a ResultFrac containing the total fractional value and one fraction per input item, in the original input order.

- The status field reports whether execution completed normally or encountered a condition such as a time or memory limit.

The implementation was compiled as a separate executable, matching the repository Makefile design. This avoids changing the team's shared runner or the other members' source files.

**02  |  ALGORITHM IMPLEMENTATION**

# Highest Value First for Fractional Knapsack

*This greedy strategy selects items by absolute value, from largest to smallest.*

## 2.1 Fractional problem definition

In the Fractional Knapsack Problem, a portion of an item may be selected. Let xᵢ be the selected fraction of item i, where 0 ≤ xᵢ ≤ 1. The objective is to maximize Σvᵢxᵢ subject to Σwᵢxᵢ ≤ W. Unlike the 0/1 variant, the final selected item may be partially included.

## 2.2 Highest Value First rule

The algorithm sorts item indices by descending item value. It then scans this order, taking an entire item when its weight fits in the remaining capacity. If the next item is too heavy, it takes exactly the fraction that fills the remaining capacity and stops.

| Function F-HVF (values, weights: array of [] integer, n, W: integer, fractions: array of [] real): real;<br>Var i, k: integer; remain_capacity, total_value: real; order: array of [] integer;<br>Begin<br>  For i ← 0 to n-1 Do<br>    fractions[i] ← 0;<br>  Done;<br>  total_value ← 0;<br>  If W ≤ 0 Then return total_value; EndIf;<br>  order ← Sort_indices_by_value_decreasing (values); // ties: smaller item ID first<br>  remain_capacity ← W;<br>  For k ← 0 to n-1 Do<br>    If remain_capacity ≤ 0 Then return total_value; EndIf;<br>    i ← order[k];<br>    If values[i] > 0 Then<br>      If weights[i] = 0 Then<br>        fractions[i] ← 1;<br>        total_value ← total_value + values[i];<br>      ElseIf weights[i] ≤ remain_capacity Then<br>        fractions[i] ← 1;<br>        total_value ← total_value + values[i];<br>        remain_capacity ← remain_capacity - weights[i];<br>      Else<br>        fractions[i] ← remain_capacity / weights[i];<br>        total_value ← total_value + fractions[i] * values[i];<br>        remain_capacity ← 0;<br>      EndIf;<br>    EndIf;<br>  Done;<br>  return total_value;<br>End; |
| --- |

*Pseudocode notation: ← denotes assignment, and Function/Var/Begin/End delimit the procedure.*

## 2.3 Implementation details

- A vector of indices is sorted instead of reordering the input items. This preserves the original item order required by ResultFrac.fractions.

- stable_sort orders items by descending value; item ID is used as a deterministic tie-breaker when values are equal.

- The selected fraction is stored at the item's original vector index. A full item has fraction 1.0; an unselected item remains 0.0.

- When the remaining capacity is smaller than an item's weight, the fraction is remainingCapacity / item.weight.

- Non-positive-value items are skipped; positive-value zero-weight items are included completely. The W ≤ 0 case returns a valid empty selection.

## 2.4 Important limitation

Highest Value First is a simple greedy heuristic, not a guaranteed optimal algorithm for Fractional Knapsack. Absolute value ignores item weight. The classical optimal greedy rule for Fractional Knapsack is to sort by value-to-weight ratio (vᵢ/wᵢ). This project includes Highest Value First as a strategy to compare against other greedy rules.

## 2.5 Complexity

| Measure | Complexity |
| --- | --- |
| Sorting | O(n log n) |
| Selection scan | O(n) |
| Total time | O(n log n) |
| Auxiliary space | O(n) for the sorted index-order array, the returned fractions array, and up to O(n) temporary sorting storage. |

## 2.6 Main Idea

Highest Value First is a greedy heuristic for Fractional Knapsack. It ranks items by their absolute values (not by value-to-weight ratio), considers the largest-value item first, and takes a whole item or the fraction that fits. Its purpose in this project is to evaluate this particular greedy rule; it is not guaranteed to produce the optimal fractional solution.

## 2.7 How the Algorithm Works

1. Initialize the fractions array to zero and prepare the original item indices.

2. Sort the indices by decreasing item value, using the item ID as a deterministic tie-breaker when values are equal.

3. Set the remaining capacity to W and the accumulated value to zero. If W is not positive, return the empty selection.

4. Visit items in sorted order. Skip non-positive-value items; take a positive-value zero-weight item completely; otherwise take a whole item when it fits.

5. If the next positive-value item is too heavy, take the fraction remaining_capacity / weight, add its proportional value, and stop because the capacity is full. Store every fraction at its original input index.

## 2.8 Theoretical Time and Space Complexity

Let n be the number of items. Initializing the fractions and scanning the sorted order each take O(n) time. Sorting n indices takes O(n log n), which dominates; therefore, the total worst-case time complexity is O(n log n).

The order array stores n indices and the fractions array stores n real values, so auxiliary space is O(n). A comparison-based stable sort may also use up to O(n) temporary space; this does not change the O(n) overall auxiliary-space bound.

**03  |  EXPERIMENTAL RESULTS AND CONCLUSION**

# Highest Value First: Results and Summary

*The following measurements are copied from the successful local run of bin/greedy_value.exe.*

## 3.1 Build and execution

| g++ -O2 -std=c++17 -Wall src/greedy_value.cpp -o bin/greedy_value.exe -static<br>.\bin\greedy_value.exe |
| --- |

The quick test processed 10 instances, each with n = 10, using one repetition and one instance per family.

## 3.2 Results for the ten instances

| Family | W | Fractional value | Time (ms) | Status | Valid |
| --- | --- | --- | --- | --- | --- |
| Uncorrelated | 2382 | 3269.213816 | 0.0083 | OK | YES |
| Weakly correlated | 3220 | 3163.220359 | 0.0012 | OK | YES |
| Strongly correlated | 2320 | 2695.450450 | 0.0012 | OK | YES |
| Subset sum | 1911 | 1911.000000 | 0.0013 | OK | YES |
| Inverse strongly correlated | 2537 | 2177.687161 | 0.0011 | OK | YES |
| Almost equal weights | 2986 | 3870.348294 | 0.0011 | OK | YES |
| Multiple optima | 240 | 2890.000000 | 0.0008 | OK | YES |
| Greedy trap | 996 | 997.000000 | 0.0009 | OK | YES |
| Small capacity | 288 | 1183.950207 | 0.0009 | OK | YES |
| Large capacity | 6363 | 4764.976339 | 0.0011 | OK | YES |

## 3.3 Interpretation and comparison

- All 10 Fractional instances completed with status OK and valid = YES.

- The measured execution times ranged from 0.0008 ms to 0.0083 ms; the runner displayed memory usage of 5248 KB for all 10 rows.

- Fractional values can be non-integer because the algorithm may select a fraction of an item.

- Evidence that the greedy rule is not optimal: the 0/1 optimum cannot exceed the fractional optimum, yet Highest Value First returned a smaller value than BFS on three instances (Uncorrelated 3269.21 vs 3310, Strongly correlated 2695.45 vs 3112, Small capacity 1183.95 vs 1288).

- BFS is exact for 0/1 Knapsack when it completes, but has exponential worst-case growth. Highest Value First is much faster in this small test, but it is a heuristic and is not guaranteed to maximize fractional value.

## 3.4 Final contribution

Highest Value First was implemented and integrated in the team's C++17 repository as src/greedy_value.cpp. The program compiled successfully with g++, ran through the shared benchmark runner, and passed all 10 quick-test validity checks.

The changes were committed and pushed to the team's GitHub main branch (commit f318c91). The quick-test results provide an initial correctness and integration check. Before the final project report is submitted, the team should run the full benchmark configuration on the required dataset sizes, preserve the generated result files, and use those complete measurements for performance graphs and conclusions.

## 3.5 Reproducibility note

The reported values are the observed output from the local quick tests, not theoretical estimates. Timing measurements are environment-dependent and may vary between runs. The test configuration should always be stated when comparing results.

Repository: https://github.com/hanane0276/knapsack-project
