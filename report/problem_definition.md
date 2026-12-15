# 2. Problem Definition

## 2.1. 0/1 Knapsack Problem

Given a set of \(n\) items, each item \(i\) has:
- A weight \(w_i\).
- A value \(v_i\).

The knapsack has a maximum capacity \(W\).

The objective is to select a subset of items that maximizes the total value while ensuring that their total weight does not exceed the knapsack capacity. Each item must either be selected entirely or not selected.

**Mathematical formulation:**

\[
\max \sum_{i=1}^{n} v_i x_i
\]

Subject to:

\[
\sum_{i=1}^{n} w_i x_i \leq W
\]

\[
x_i \in \{0,1\}, \quad i=1,\ldots,n
\]

Where:
- \(x_i=1\) if item \(i\) is selected.
- \(x_i=0\) otherwise.
- \(W\) is the maximum capacity of the knapsack.

## 2.2. Fractional Knapsack Problem

The Fractional Knapsack Problem has the same objective and capacity constraint as the 0/1 variant. However, items can be divided, so it is possible to select only a fraction of an item.

The objective is to maximize the total value while ensuring that the total selected weight does not exceed the knapsack capacity.

**Mathematical formulation:**

\[
\max \sum_{i=1}^{n} v_i x_i
\]

Subject to:

\[
\sum_{i=1}^{n} w_i x_i \leq W
\]

\[
0 \leq x_i \leq 1, \quad i=1,\ldots,n
\]

Where:
- \(x_i\) represents the fraction of item \(i\) selected.
- \(x_i=0\) means the item is not selected.
- \(x_i=1\) means the entire item is selected.
- \(0<x_i<1\) means only a fraction of the item is selected.
- \(W\) is the maximum capacity of the knapsack.
