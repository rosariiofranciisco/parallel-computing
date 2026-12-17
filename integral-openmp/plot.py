"""Draw speedup and efficiency figures from the RESULT lines of the program output.

Usage: python plot.py results/out.txt
Writes figures/speedup_side_by_side.png and figures/efficiency_side_by_side.png.
"""
import os
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

fname = sys.argv[1] if len(sys.argv) > 1 else "results/out.txt"
data = {"critical": {}, "reduction": {}}
for line in open(fname):
    parts = line.split()
    if len(parts) == 6 and parts[0] == "RESULT":
        data[parts[1]][int(parts[2])] = float(parts[5])

os.makedirs("figures", exist_ok=True)
ps = [1, 2, 3, 4]
style = {"critical": ("tab:blue", "o"), "reduction": ("tab:orange", "s")}

fig, axes = plt.subplots(1, 2, figsize=(11, 4.5), sharey=True)
for ax, name in zip(axes, ("critical", "reduction")):
    color, marker = style[name]
    ax.plot(ps, ps, "k--", label="Ideal S = p")
    xs = sorted(data[name])
    ys = [data[name][x] for x in xs]
    ax.plot(xs, ys, color=color, marker=marker, markersize=8, label=name)
    for x, y in zip(xs, ys):
        ax.annotate(f"{y:.3f}", (x, y), textcoords="offset points", xytext=(6, -14), fontsize=8)
    ax.set_xlabel("Number of threads p")
    ax.set_title(f"{name} version")
    ax.set_xticks(ps)
    ax.set_ylim(0.6, 4.4)
    ax.grid(True)
    ax.legend(loc="upper left")
axes[0].set_ylabel("Speedup S")
fig.suptitle("Speedup S(p), N = 10^6")
fig.tight_layout()
fig.savefig("figures/speedup_side_by_side.png", dpi=150)

fig, axes = plt.subplots(1, 2, figsize=(11, 4.5), sharey=True)
for ax, name in zip(axes, ("critical", "reduction")):
    color, marker = style[name]
    ax.plot(ps, [1] * len(ps), "k--", label="Ideal E = 1")
    xs = sorted(data[name])
    ys = [data[name][x] / x for x in xs]
    ax.plot(xs, ys, color=color, marker=marker, markersize=8, label=name)
    for x, y in zip(xs, ys):
        ax.annotate(f"{y:.4f}", (x, y), textcoords="offset points", xytext=(6, -14), fontsize=8)
    ax.set_xlabel("Number of threads p")
    ax.set_title(f"{name} version")
    ax.set_xticks(ps)
    ax.set_ylim(0.99, 1.005)
    ax.grid(True)
    ax.legend(loc="lower left")
axes[0].set_ylabel("Efficiency E = S / p")
fig.suptitle("Efficiency E(p), N = 10^6 (note the zoomed y-axis)")
fig.tight_layout()
fig.savefig("figures/efficiency_side_by_side.png", dpi=150)
