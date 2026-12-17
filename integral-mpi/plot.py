"""Draw speedup and efficiency figures from the benchmark table.

Usage: python plot.py results/results.txt
Writes figures/speedup.png and figures/efficiency.png.
"""
import os
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

fname = sys.argv[1] if len(sys.argv) > 1 else "results/results.txt"
data = {}
for line in open(fname):
    parts = line.split()
    if len(parts) == 5 and parts[0].isdigit():
        n, p, sp = int(parts[0]), int(parts[1]), float(parts[4])
        data.setdefault(n, {})[p] = sp

os.makedirs("figures", exist_ok=True)
labels = {1000: "N = 10^3", 1000000: "N = 10^6", 100000000: "N = 10^8"}
style = {1000: ("tab:green", "^"), 1000000: ("tab:orange", "s"), 100000000: ("tab:blue", "o")}
ps = sorted(next(iter(data.values())))

plt.figure(figsize=(7.5, 5.5))
plt.plot(ps, ps, color="lightgrey", linewidth=5, label="Ideal S = p", zorder=1)
for n in sorted(data):
    color, marker = style[n]
    ys = [data[n][p] for p in ps]
    plt.plot(ps, ys, color=color, marker=marker, markersize=7, linewidth=1.8, label=labels[n], zorder=2)
plt.xlabel("Number of processes p")
plt.ylabel("Speedup S(p)")
plt.title("Speedup of the MPI integration")
plt.xticks(ps)
plt.grid(True, linestyle=":", alpha=0.6)
plt.legend(loc="upper left")
plt.tight_layout()
plt.savefig("figures/speedup.png", dpi=150)
plt.close()

plt.figure(figsize=(7.5, 5.5))
plt.axhline(1.0, color="lightgrey", linewidth=5, label="Ideal E = 1", zorder=1)
for n in sorted(data):
    color, marker = style[n]
    ys = [data[n][p] / p for p in ps]
    plt.plot(ps, ys, color=color, marker=marker, markersize=7, linewidth=1.8, label=labels[n], zorder=2)
plt.xlabel("Number of processes p")
plt.ylabel("Efficiency E = S / p")
plt.title("Efficiency of the MPI integration")
plt.xticks(ps)
plt.ylim(0, 1.1)
plt.grid(True, linestyle=":", alpha=0.6)
plt.legend(loc="lower left")
plt.tight_layout()
plt.savefig("figures/efficiency.png", dpi=150)
plt.close()
