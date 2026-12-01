import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

if len(sys.argv) != 3:
    print(f"usage: {sys.argv[0]} <nbody.csv> <image.png>")
    sys.exit(1)

data = np.loadtxt(sys.argv[1], delimiter=",", skiprows=1, ndmin=2)
n = (data.shape[1] - 1) // 2

fig, ax = plt.subplots(figsize=(7, 7))
for q in range(n):
    x = data[:, 1 + 2*q]
    y = data[:, 2 + 2*q]
    ax.plot(x, y, linewidth=0.8)
    ax.plot(x[-1], y[-1], "o", markersize=3, color="black")
ax.set_aspect("equal")
ax.set_xlabel("x")
ax.set_ylabel("y")
ax.set_title(f"Траектории, {n} тел, t от 0 до {data[-1, 0]:g}")
fig.savefig(sys.argv[2], dpi=150, bbox_inches="tight")
