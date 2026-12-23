# NetSentinel

**Large-Scale Network Congestion Hotspot Detection and Infrastructure Failure Analytics Engine**

- Student: Muhammad Daniyal
- Registration: 250201102
- Section: CS6B
- Course: 209111 — Data Structures
- Institute: Institute of Space Technology, Islamabad

## 1. Project overview

NetSentinel analyzes structured synthetic network events to support congestion and infrastructure-failure monitoring. It compares three manually implemented data structures on the same records: an unsorted dynamic array, an AVL tree keyed by event ID, and a binary max heap ordered by severity.

## 2. Dataset

The supplied dataset is `data/network_events.csv`. Each row contains event ID, source IP, destination IP, node ID, packet count, traffic volume, latency, failure count, severity, and timestamp. The project dataset contains 100,000 records. Use `data_scripts/validate_data.cpp` to validate it.

## 3. Data structures and theoretical complexity

| Operation | Unsorted Dynamic Array | AVL Tree | Binary Max Heap |
|---|---:|---:|---:|
| Insert (unique ID, amortized) | O(1) | O(log n) | O(log n) |
| Search by event ID | O(n) | O(log n) | O(n) |
| Update by event ID | O(n) | O(log n) | O(n) |
| Delete by event ID | O(n) | O(log n) | O(n) |
| Highest severity | O(n) | O(n) | O(1) |
| Storage | O(n) | O(n) | O(n) |

The dynamic array's ordinary `insert` checks for duplicate IDs and is O(n); `insertUnique` is used only when IDs are already known to be unique. Heap search/update/delete by arbitrary ID require a linear scan before restoring heap order. AVL operations are logarithmic because the tree remains height-balanced.

## 4. Build and run (Windows PowerShell, from repository root)

```powershell
g++ -std=c++17 -O2 src/main.cpp -o netsentinel.exe
.\netsentinel.exe
```

Choose option 1 to load `data/network_events.csv`, then use the menu to search, update, delete, retrieve highest priority, or display Top-K heap events.

## 5. Mixed-operation stress workload

```powershell
g++ -std=c++17 -O2 tests/mixed_operations_stress.cpp -o mixed_stress.exe
.\mixed_stress.exe
```

This program loads the dataset into each structure and applies the same deterministic 10,000-operation sequence to each: 2,000 searches, 2,000 updates, 2,000 deletions, 2,000 insertions, and 2,000 highest-priority queries. It reports operation counts, not elapsed time or peak memory. Run it from the repository root.

## 6. Existing benchmark

`benchmarks/benchmark.cpp` measures separate batches for insertion, search, update, deletion, and priority retrieval at N = 10,000, 25,000, 50,000, and 100,000, with five repetitions. The raw results are in `benchmarks/results.csv` (microseconds); the plotting script is `benchmarks/plot_results.py`. Batch times must not be described as single-operation times. Peak RAM is not currently measured by this benchmark.

## 7. Tests and utilities

- `tests/data_structure_tests.cpp` — data structure correctness tests.
- `data_scripts/generate_data.cpp` — reproducible synthetic dataset generator.
- `data_scripts/validate_data.cpp` — dataset validation utility.
- `benchmarks/` — benchmark source, CSV results, and plots.
- `report/` — technical report files.

## 8. Repository

https://github.com/muhammad-daniyal12/DS-Project-250201102-CS6B

## 9. Limitations and measurement honesty

The mixed workload above is a functional stress test; it does not itself produce timing or memory metrics. The existing benchmark provides operation-batch timings. Peak RAM must be measured separately on the target Windows system before it is reported. Do not infer or fabricate memory values.
