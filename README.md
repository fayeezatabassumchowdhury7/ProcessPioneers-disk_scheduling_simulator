# Disk Scheduling Simulator

Team **Process Pioneers** (Team 8) - Operating Systems lab project.

Members: Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)

A terminal simulator for six disk scheduling algorithms (FCFS, SSTF, SCAN, C-SCAN,
LOOK, C-LOOK) with **dynamic request arrivals**, **fairness metrics** and an
automatic **best-algorithm report** generated from the measured results.

## Build and run (Ubuntu / WSL2)

```bash
make          # builds ./disksim and ./sim_test
./disksim     # interactive menu
make test     # runs the automatic tests
```

Needs only `g++` (C++17) and `make`.

## Quick demo

```
./disksim
Choice: 1
File path: examples/textbook.txt
Choice: 6        (compare all algorithms)
Choice: 7        (best-algorithm report)
```

Other example files: `examples/idle_gap.txt` (head idles until a late request arrives),
`examples/dynamic.txt` (requests arrive while the head moves),
`examples/sstf_starvation.txt` (shows SSTF starvation, run option 7).

## Input file format

```
# disk head direction countJump     (direction R or L, countJump 1 or 0)
200 53 L 1
# cylinder arrival                  (arrival is optional, default 0)
98 0
183 0
```

## Menu

| Option | What it does |
|---|---|
| 1 / 2 / 3 | Load a file, enter data manually, or generate a random workload (uniform, clustered, sequential, starvation) |
| 4 | Show the current workload |
| 5 | Run one algorithm: per-request table, service order and head-path chart |
| 6 | Comparison table of all six algorithms (best value in each column marked with `*`) |
| 7 | Best-algorithm report |
| 8 | Export results to CSV (`<name>_summary.csv`, `<name>_requests.csv`) |
| 9 | Count or do not count the C-SCAN / C-LOOK return jump |
| 10 | Save the current workload to a file |

## Rules used by the simulator

- **Clock:** moving the head by 1 cylinder takes 1 time unit.
- **Dynamic arrivals:** at each decision the queue contains every request with `arrival <= clock`.
  If the queue is empty the head waits and the clock jumps to the next arrival (idle gap).
- **FCFS and SSTF** pick a target and finish that seek before looking at new arrivals.
  **SCAN, LOOK, C-SCAN and C-LOOK** move one cylinder at a time, so a request that appears in
  front of the head is served on the way.
- **Return jump** of C-SCAN / C-LOOK: counted as seek distance by default (menu option 9 changes this).
- **Tie-break:** when two requests are equally near (SSTF), the one that arrived earlier is chosen.
- **Wait** = time the head reaches the request - arrival time.
- **Skipped** (for one request) = number of requests served before it that arrived after it.
- **Fairness** in the report = longest wait; if every request arrives at time 0 it is the largest skipped count.

## Source files (`src/`)

| File | Role |
|---|---|
| `types.h` | Shared structs and function declarations |
| `simulator.cpp` | Simulation clock (queue, arrivals, idle gaps) |
| `policies.h` | Declarations of the six algorithm functions |
| `fcfs.cpp`, `sstf.cpp`, `scan.cpp`, `cscan.cpp`, `look.cpp`, `clook.cpp` | One algorithm per file: how the head moves next |
| `metrics.cpp` | Wait, skipped and average calculations |
| `report.cpp` | Tables, head-path chart, comparison table |
| `best_report.cpp` | Best-algorithm report text built from the results |
| `input.cpp` | File loading, saving and validation |
| `generator.cpp` | Random workload generator (seeded, repeatable) |
| `csv_export.cpp` | CSV export |
| `main.cpp` | Menu |
| `test_sim.cpp` | Automatic tests |

## Repository layout

```
Makefile  README.md  .gitignore
src/        source code of the simulator and its tests
legacy/     first version (fixed queue, no arrival times), kept for reference
examples/   sample input files
tests/      test report
docs/       proposal, design, concepts, user guide, code explanations, AI usage log
```

`make legacy` builds the first version as `./disksim_legacy`.

## Documentation

See `docs/` (proposal, design, code explanations, AI usage log) and `tests/TEST_REPORT.md`.
