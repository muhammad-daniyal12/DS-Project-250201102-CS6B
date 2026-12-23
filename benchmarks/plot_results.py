import csv
import os
import matplotlib.pyplot as plt

CSV_FILE = "benchmarks/results.csv"
PLOT_DIR = "benchmarks/plots"

os.makedirs(PLOT_DIR, exist_ok=True)

data = {}

with open(CSV_FILE, "r", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        structure = row["Structure"]
        data.setdefault(structure, []).append(row)

operations = {
    "Insertion Time": "Insertion_us",
    "Search Time (1000 operations)": "Search1000_us",
    "Update Time (1000 operations)": "Update1000_us",
    "Deletion Time (1000 operations)": "Delete1000_us",
    "Priority Retrieval Time (100 operations)": "Priority100_us"
}

for title, column in operations.items():
    plt.figure(figsize=(10, 6))

    for structure, rows in data.items():
        rows.sort(key=lambda item: int(item["DatasetSize"]))

        sizes = [int(row["DatasetSize"]) for row in rows]
        times = [float(row[column]) for row in rows]

        plt.plot(sizes, times, marker="o", linewidth=2, label=structure)

    plt.title("NetSentinel - " + title)
    plt.xlabel("Dataset Size (Number of Events)")
    plt.ylabel("Execution Time (Microseconds)")
    plt.yscale("log")
    plt.xticks([10000, 25000, 50000, 100000])
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()

    filename = title.lower().replace(" ", "_")
    filename = filename.replace("(", "").replace(")", "")
    filename = filename.replace("-", "")
    output = os.path.join(PLOT_DIR, filename + ".png")

    plt.savefig(output, dpi=300)
    plt.close()

    print("Generated:", output)

print("\nAll five benchmark plots generated successfully.")