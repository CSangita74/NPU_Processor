import csv, matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
r = list(csv.DictReader(open("docs/sparsity.csv")))
x = [int(i["zero_pct"]) for i in r]; y = [float(i["skipped_pct"]) for i in r]
plt.figure(figsize=(7,4.2)); plt.plot(x, y, "o-")
plt.xlabel("Zeros in the input matrices (%)"); plt.ylabel("Multiplications skipped (%)")
plt.title("More zeros, more work skipped (1000 random tests per point)")
plt.grid(alpha=.3); plt.tight_layout(); plt.savefig("docs/sparsity.png", dpi=150)
