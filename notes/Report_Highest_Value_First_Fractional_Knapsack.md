# Mini-Report: Highest Value First

**Problem:** Fractional Knapsack  |  **Method:** greedy heuristic  |  **Source file:** `src/greedy_value.cpp`  |  **Function:** `greedyValue`

## 1. Main Idea

Highest Value First is a greedy heuristic for the Fractional Knapsack Problem. It sorts items by **descending absolute value** and considers the most valuable item first.

An item is selected completely if it fits in the remaining capacity. If it does not fit, the algorithm takes only the fraction that fills the knapsack and then stops. Unlike 0/1 Knapsack, fractional selection is allowed.

**Important:** this method sorts by absolute value, not by value-to-weight ratio. Therefore, it is not guaranteed to find the optimal solution to Fractional Knapsack. It is implemented as a strategy for comparison with other approaches.

## 2. Data Structures

| Name | Role |
|---|---|
| `order` | Array of item indices sorted by decreasing value; the original input order is preserved. |
| `fractions` | Array where each entry stores the selected fraction of the corresponding input item (from 0 to 1). |
| `remain_capacity` | Capacity still available in the knapsack. |
| `total_value` | Total value accumulated from the selected full or partial items. |
| `i`, `k` | Indices used to access items and traverse the sorted order. |

## 3. How It Works

1. Initialize all entries in `fractions` to 0 and set `total_value` to 0.
2. If the capacity `W` is not positive, return an empty selection.
3. Sort the item indices by decreasing item value. If values are equal, the smaller item ID comes first.
4. Visit the items in that order. Skip items with non-positive values.
5. Include a positive-value item with zero weight completely. Otherwise, take the whole item if it fits.
6. If the item is too heavy, take the fraction `remain_capacity / weight`, add its proportional value, and stop because the knapsack is full.
7. Store each selected fraction at the item's original input index and return the total value.

## 4. Pseudocode

```text
Function F-HVF (values, weights: array of [] integer, n, W: integer,
                fractions: array of [] real): real;
Var i, k: integer; remain_capacity, total_value: real;
    order: array of [] integer;
Begin
  For i ← 0 to n-1 Do
    fractions[i] ← 0;
  Done;

  total_value ← 0;
  If W <= 0 Then
    return total_value;
  EndIf;

  order ← Sort_indices_by_value_decreasing (values);
  remain_capacity ← W;

  For k ← 0 to n-1 Do
    If remain_capacity <= 0 Then
      return total_value;
    EndIf;

    i ← order[k];
    If values[i] > 0 Then
      If weights[i] = 0 Then
        fractions[i] ← 1;
        total_value ← total_value + values[i];
      ElseIf weights[i] <= remain_capacity Then
        fractions[i] ← 1;
        total_value ← total_value + values[i];
        remain_capacity ← remain_capacity - weights[i];
      Else
        fractions[i] ← remain_capacity / weights[i];
        total_value ← total_value + fractions[i] * values[i];
        remain_capacity ← 0;
      EndIf;
    EndIf;
  Done;

  return total_value;
End;
```

*Tie-breaking rule: when two items have the same value, the smaller item ID is considered first.*

## 5. Theoretical Complexity Analysis

Let `n` be the number of items.

### Time complexity: \(O(n \log n)\)

Initializing the fractions array takes \(O(n)\). Sorting the `n` item indices takes \(O(n \log n)\), and scanning the sorted order takes \(O(n)\). Sorting dominates, so the total worst-case time complexity is **\(O(n \log n)\)**.

### Space complexity: \(O(n)\)

The `order` array stores `n` indices and the `fractions` array stores `n` real values. The sorting procedure may also use up to \(O(n)\) temporary space. Therefore, the auxiliary-space complexity is **\(O(n)\)**.

## 6. Quick-Test Results

The executable was compiled with `g++` and run through the shared benchmark runner on 10 Fractional Knapsack instances with `n = 10`.

- All 10 instances completed with status `OK`.
- All 10 returned solutions passed the runner's validity checks.
- Measured execution times ranged from **0.0008 ms to 0.0083 ms**.
- The runner reported memory usage of **5248 KB** for all 10 rows.

These results are from the quick test only; execution times may vary between runs and computers.

## 7. Output and Conclusion

The function returns a `ResultFrac` containing the total fractional value, the selected fraction for each item in the original input order, and a status.

Highest Value First is simple and fast, but it is only a greedy heuristic. Because it uses absolute value instead of value-to-weight ratio, it may produce a non-optimal fractional solution. Its results should therefore be interpreted as a comparison strategy, not as a guaranteed optimum.
