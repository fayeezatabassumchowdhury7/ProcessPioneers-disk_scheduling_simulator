# Design

**Team:** Process Pioneers (Team 8)  
**Members:** Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)


## 1. Structure

```
main.cpp ──> input.cpp (load, save, validate)
   │         generator.cpp (random workloads)
   │
   ├──> simulator.cpp ──> fcfs.cpp / sstf.cpp / scan.cpp / cscan.cpp / look.cpp / clook.cpp
   │         │
   │         └──> metrics.cpp (wait, skipped, averages)
   │
   ├──> report.cpp (tables, head-path chart, comparison table)
   ├──> best_report.cpp (written report from the results)
   └──> csv_export.cpp
```

`types.h` holds the shared structs. `policies.h` declares the six algorithm functions.

## 2. Data structures (`types.h`)

| Struct | Meaning |
|---|---|
| `Request` | `id`, `cylinder`, `arrival` |
| `Config` | `disk` (cylinders 0..disk-1), `head`, `dir` (+1 = R, -1 = L), `countJump` |
| `Served` | one served request: `time` (when the head reached it), `wait`, `seek`, `skipped` |
| `Result` | one algorithm run: `order` (list of `Served`), `path` (for the chart), totals and fairness metrics |

## 3. Simulation clock (`simulator.cpp`)

Rules:
1. Moving the head 1 cylinder costs 1 time unit.
2. The clock starts at 0. The request list is copied and sorted by arrival time, so the
   caller's list is never changed.
3. Each round:
   1. every request with `arrival <= clock` joins the pending queue;
   2. every pending request at the current head cylinder is served (cost 0), and its
      wait, seek distance and time are recorded;
   3. if the queue is empty, the head waits and the clock jumps to the next arrival (idle gap);
   4. otherwise the chosen algorithm moves the head, and the clock advances by the cost.
4. The loop ends when all requests are served.

`moveHead()` only calls the algorithm function of the chosen algorithm.

## 4. The algorithms

| Algorithm | How the head moves | File |
|---|---|---|
| FCFS | One move to the oldest pending request | `fcfs.cpp` |
| SSTF | One move to the nearest pending request; tie: the older request | `sstf.cpp` |
| SCAN | One cylinder per step in the current direction; at the disk end it reverses | `scan.cpp` |
| C-SCAN | Like SCAN in one direction; at the disk end it jumps to the other end | `cscan.cpp` |
| LOOK | Like SCAN, but reverses as soon as no pending request is in front | `look.cpp` |
| C-LOOK | Like C-SCAN, but jumps straight to the farthest pending request behind | `clook.cpp` |

**Why two styles?** FCFS and SSTF choose a target and finish that seek, so a request that
arrives during the seek has to wait (a real disk does not abandon a seek). The sweep algorithms
move one cylinder at a time, so a request that appears in front of the head is served on the way.

**Direction changes:** SCAN reverses at cylinder 0 or disk-1. LOOK reverses when `anyAhead()` is
false. C-SCAN and C-LOOK never change direction; they jump.

## 5. Conventions (decisions we made)

| Topic | Decision |
|---|---|
| C-SCAN / C-LOOK return jump | Counted as seek distance by default (disk-1 for C-SCAN, the real distance for C-LOOK). Menu option 9 switches it off. Every table uses the same setting. |
| Request at the head position | Served immediately at cost 0, before the head moves |
| SSTF tie | The request that arrived earlier |
| Time unit | 1 cylinder = 1 time unit |
| Start of SCAN / LOOK | Starts in the direction chosen by the user |
| SCAN end trip | SCAN goes to the disk end only while requests are still pending |

## 6. Metrics (`metrics.cpp`)

- **Wait** of a request = time the head reaches it - arrival time.
- **Seek** of a request = cylinders moved since the previous served request.
- **Total seek** = sum of all seek distances. **Average seek** = total / n.
- **Average wait**, **maximum wait**, **wait standard deviation** over all requests.
- **Skipped** of a request = number of requests served *before* it that arrived *after* it
  (same arrival time: the larger id counts as later). FCFS always has skipped = 0.

Example: three requests arrive in the order A, B, C and are served C, A, B. C has skipped 0,
A has skipped 1 (C), B has skipped 1 (C). Total skipped = 2, maximum skipped = 1.

## 7. Best-algorithm report (`best_report.cpp`)

All text is built from the results:
1. Lowest total seek -> the most efficient algorithm.
2. Fairness value: longest wait if requests arrive over time, otherwise the largest skipped count
   (when every request arrives at time 0, wait only reflects the finishing time).
3. If the most efficient algorithm is also the fairest: it is best for both. Otherwise the report
   states both names, the numbers, and how much extra head movement the fairer one needs (%).
4. Starvation signal: the algorithm whose worst case is at least 3 times its average
   (for example SSTF: average wait 6.0, worst 301.0).

## 8. Input and validation (`input.cpp`, `main.cpp`)

All input is read as whole lines and converted with checks, so wrong input never crashes the
program; the user is asked again. Rejected: disk size < 1 or > 1,000,000, head outside the disk,
direction other than R/L, empty queue, more than 100,000 requests, cylinder outside the disk,
negative arrival time, arrival time above 1,000,000,000, return-jump flag other than 0 or 1,
numbers that are too big or not numbers at all, wrong file format (the error names the line number).

## 9. Known limits

- The simulator advances the clock cylinder by cylinder for sweep algorithms, so a huge disk with
  a very long sweep is slower (fine for disks up to the allowed 1,000,000 cylinders in practice).
- Rotational latency and transfer time are not modelled; only seek distance counts.
- The seek-time model (a + b*sqrt(distance)) is not implemented (optional item).
