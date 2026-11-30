import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

if len(sys.argv) != 3:
    print(f"usage: {sys.argv[0]} <points.csv> <image.png>")
    sys.exit(1)

points = np.loadtxt(sys.argv[1], delimiter=",", skiprows=1)

fig, ax = plt.subplots(figsize=(7, 7))
ax.scatter(points[:, 0], points[:, 1], s=0.05, c="black", linewidths=0)
ax.set_xlim(-2.0, 0.5)
ax.set_ylim(-1.25, 1.25)
ax.set_aspect("equal")
ax.set_xlabel("Re c")
ax.set_ylabel("Im c")
ax.set_title(f"Множество Мандельброта, {len(points)} точек")
fig.savefig(sys.argv[2], dpi=150, bbox_inches="tight")
