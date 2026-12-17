"""Draws the 4 report graphs from the *_results.txt files (run it in their folder)."""
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

NAMES = {"recursive_dfs": "Recursive DFS", "iterative_dfs": "Iterative DFS", "bfs": "BFS",
         "dp_topdown": "Top-Down DP", "dp_bottomup": "Bottom-Up DP",
         "greedy_value": "Highest value", "greedy_weight": "Lowest weight",
         "greedy_ratio": "Highest ratio"}
D = {a: pd.read_csv(f"{a}_results.txt", sep="|") for a in NAMES}

def stats(a):
    d = D[a]
    ok = d[d.status == "OK"]                      # failed runs have no time
    return ok.groupby("n").time_ms.mean(), ok.groupby("n").size()

def graph(filename, algos, show_solved=True):
    fig, axes = plt.subplots(1, 2 if show_solved else 1,
                             figsize=(10 if show_solved else 7, 3.6), squeeze=False)
    for a, marker in zip(algos, "os^Dv"):
        mean, count = stats(a)
        axes[0][0].plot(mean.index, mean.values, marker=marker, ms=4, label=NAMES[a])
        if show_solved:
            axes[0][1].plot(count.index, count.values, marker=marker, ms=4, label=NAMES[a])
    ylabels = ["Mean time of solved instances (ms)", "Solved instances (out of 20)"]
    for ax, label in zip(axes[0], ylabels):
        ax.set_xscale("log"); ax.set_xlabel("Number of items n"); ax.set_ylabel(label)
        ax.grid(alpha=0.3); ax.legend(fontsize=8)
    axes[0][0].set_yscale("log")
    fig.tight_layout(); fig.savefig(filename); plt.close(fig)

graph("graph1_exhaustive.pdf", ["recursive_dfs", "iterative_dfs", "bfs"])
graph("graph2_dp.pdf", ["dp_topdown", "dp_bottomup"])
graph("graph3_exhaustive_vs_dp.pdf",
      ["recursive_dfs", "iterative_dfs", "bfs", "dp_topdown", "dp_bottomup"])
graph("graph4_greedy.pdf", ["greedy_value", "greedy_weight", "greedy_ratio"], show_solved=False)
