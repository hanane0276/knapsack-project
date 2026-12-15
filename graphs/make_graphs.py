import os
import glob
import matplotlib.pyplot as plt

RESULTS_DIR = "results"
OUT_DIR = "graphs"

def parse_result_file(path):
    """Parse a results file into a list of dicts."""
    rows = []
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("instance|") or line.startswith("Algorithm"):
                continue
            parts = line.split("|")
            if len(parts) < 9:
                continue
            rows.append({
                "instance": parts[0],
                "family": parts[1],
                "n": int(parts[2]) if parts[2].isdigit() else None,
                "W": int(parts[3]) if parts[3].isdigit() else None,
                "time_ms": float(parts[4]) if parts[4] else None,
                "value": float(parts[5]) if parts[5] else None,
                "memory_kb": int(parts[6]) if parts[6].isdigit() else None,
                "status": parts[7],
                "valid": parts[8],
            })
    return rows

def load_all_results():
    all_data = {}
    for path in glob.glob(os.path.join(RESULTS_DIR, "*.txt")):
        algo = os.path.splitext(os.path.basename(path))[0]
        all_data[algo] = parse_result_file(path)
    return all_data

def plot_exhaustive_times(data):
    plt.figure(figsize=(8, 5))
    for algo in ["recursive_dfs_results", "iterative_dfs_results", "bfs_results"]:
        if algo in data:
            points = [(r["n"], r["time_ms"]) for r in data[algo] if r["time_ms"] is not None]
            points.sort()
            if points:
                xs, ys = zip(*points)
                plt.plot(xs, ys, marker="o", label=algo.replace("_results", ""))
    plt.xlabel("n (number of items)")
    plt.ylabel("Time (ms)")
    plt.title("Exhaustive Search: Execution Time vs n")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(os.path.join(OUT_DIR, "exhaustive_times.png"))
    plt.close()

def plot_dp_times(data):
    plt.figure(figsize=(8, 5))
    for algo in ["dp_topdown_results", "dp_bottomup_results"]:
        if algo in data:
            points = [(r["n"], r["time_ms"]) for r in data[algo] if r["time_ms"] is not None]
            points.sort()
            if points:
                xs, ys = zip(*points)
                plt.plot(xs, ys, marker="o", label=algo.replace("_results", ""))
    plt.xlabel("n (number of items)")
    plt.ylabel("Time (ms)")
    plt.title("Dynamic Programming: Execution Time vs n")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(os.path.join(OUT_DIR, "dp_times.png"))
    plt.close()

def plot_greedy_times(data):
    plt.figure(figsize=(8, 5))
    for algo in ["greedy_value_results", "greedy_weight_results", "greedy_ratio_results"]:
        if algo in data:
            points = [(r["n"], r["time_ms"]) for r in data[algo] if r["time_ms"] is not None]
            points.sort()
            if points:
                xs, ys = zip(*points)
                plt.plot(xs, ys, marker="o", label=algo.replace("_results", ""))
    plt.xlabel("n (number of items)")
    plt.ylabel("Time (ms)")
    plt.title("Fractional Knapsack: Greedy Strategies Execution Time vs n")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(os.path.join(OUT_DIR, "greedy_times.png"))
    plt.close()

def plot_exhaustive_vs_dp(data):
    plt.figure(figsize=(8, 5))
    for algo in ["recursive_dfs_results", "iterative_dfs_results", "bfs_results",
                 "dp_topdown_results", "dp_bottomup_results"]:
        if algo in data:
            points = [(r["n"], r["time_ms"]) for r in data[algo] if r["time_ms"] is not None]
            points.sort()
            if points:
                xs, ys = zip(*points)
                plt.plot(xs, ys, marker="o", label=algo.replace("_results", ""))
    plt.xlabel("n (number of items)")
    plt.ylabel("Time (ms)")
    plt.title("Exhaustive Search vs Dynamic Programming")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(os.path.join(OUT_DIR, "exhaustive_vs_dp.png"))
    plt.close()

def main():
    data = load_all_results()
    if not data:
        print("No results files found in results/. Run the algorithms first with --all.")
        return
    plot_exhaustive_times(data)
    plot_dp_times(data)
    plot_greedy_times(data)
    plot_exhaustive_vs_dp(data)
    print("Graphs saved in", OUT_DIR)

if __name__ == "__main__":
    main()
    