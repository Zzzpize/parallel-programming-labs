import sys
import random

if len(sys.argv) not in (3, 4):
    print(f"usage: {sys.argv[0]} <n> <output_file> [seed]")
    sys.exit(1)

n = int(sys.argv[1])
random.seed(int(sys.argv[3]) if len(sys.argv) == 4 else 1)

with open(sys.argv[2], "w") as f:
    f.write(f"{n}\n")
    for _ in range(n):f.write(" ".join(f"{x:.6e}" for x in [random.uniform(1e9, 1e10), *[random.uniform(-100.0, 100.0) for _ in range(3)], *[random.uniform(-0.1, 0.1) for _ in range(3)]]) + "\n")
