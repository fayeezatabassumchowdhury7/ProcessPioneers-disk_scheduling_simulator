# Project Proposal - Disk Scheduling Simulator

**Team:** Process Pioneers (Team 8)

**Members:**

| Name | ID |
|---|---|
| Fayeeza Tabassum Chowdhury | 242-115-222 |
| Tafhima Murshed Adri | 242-115-230 |

**Assigned project:** Disk Scheduling Simulator with Dynamic Arrivals, Fairness Metrics and Best-Algorithm Report

**Language and tools:** C++17, g++ with a Makefile, terminal application on Ubuntu / WSL2. Standard library only; all scheduling logic is our own code.

---

## 1. Problem

A hard disk serves many read/write requests. Moving the head from one cylinder to another (the seek) is the slowest part of an access, and its time grows with the distance travelled. The order in which requests are served changes the total head movement and also how long each request waits.

Textbook examples use a fixed queue in which every request is already waiting. A real disk keeps receiving new requests while the head is moving. An algorithm that gives the lowest total movement can leave one request waiting for a very long time (starvation). Students need a tool that shows both effects with real numbers.

## 2. Solution

A terminal simulator that runs six disk scheduling algorithms (FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK) on the same workload, where every request has an arrival time. A simulation clock decides which requests are in the queue at each moment. The program measures head movement and fairness, prints comparison tables, and writes a "best algorithm" report whose text is generated from the measured numbers.

## 3. Features

**Core (MVP)**
1. Input from a file or by hand, with validation (empty queue, cylinder out of range, bad direction, negative arrival time). Wrong input never crashes the program.
2. FCFS, SSTF, SCAN and C-SCAN, always working on a copy of the queue.
3. Service order, seek distance of every move, total and average seek distance.
4. Text chart of the head path.
5. Interactive menu and a comparison table of all algorithms.

**Advanced (chosen)**
1. LOOK and C-LOOK.
2. Dynamic arrivals: requests carry arrival times and join the queue while the head moves (simulation clock, including idle gaps).
3. Fairness metrics per algorithm: average and maximum waiting time, wait standard deviation, number of skipped requests. They show SSTF starvation with numbers.
4. Original feature: automatic best-algorithm report, generated from the metrics (for example "SSTF has the lowest average wait but its worst request waits about 50 times longer").
5. Random workload generator (uniform, clustered, sequential, SSTF-starvation demo) with a seed, so results are repeatable.
6. CSV export of the results.

**Optional (only if time remains)**
- Seek-time model (a + b * sqrt(distance)).
- SSD versus HDD discussion (written in `docs/OS_CONCEPTS.md`).

We plan to finish the core list and about 60% of the advanced list, as the guidelines ask.

## 4. Decisions we will document

| Topic | Decision |
|---|---|
| C-SCAN / C-LOOK return jump | Counted as seek distance by default; a menu option switches it off. The same setting is used in every table. |
| Tie-break (SSTF) | The request that arrived earlier |
| Time unit | 1 cylinder of head movement = 1 time unit |
| Fairness | Longest wait; if all requests arrive at time 0, the largest "skipped" count |

## 5. OS concepts covered

Disk structure (tracks, cylinders), seek time versus rotational latency, head scheduling algorithms, starvation and aging of waiting time, fairness versus throughput, why scheduling matters less for SSDs.

## 6. Team roles

| Member | Main modules |
|---|---|
| Fayeeza Tabassum Chowdhury | `simulator.cpp`, `fcfs.cpp`, `sstf.cpp`, `scan.cpp`, `cscan.cpp`, `metrics.cpp`, `test_sim.cpp` |
| Tafhima Murshed Adri | `look.cpp`, `clook.cpp`, `input.cpp`, `main.cpp`, `report.cpp`, `best_report.cpp`, `generator.cpp`, `csv_export.cpp` |

Both members write documentation and examples, and both commit to GitHub. Every member must be able to explain every algorithm and every file. We hold a weekly 20-minute teach-back.

## 7. Plan (about 4 weeks)

| Week | Goal |
|---|---|
| 0 (days 1-3) | Team, repository, this proposal |
| 1 (days 4-10) | Baseline algorithms on a fixed queue, first working menu |
| 2 (days 11-17) | MVP works end to end: input, six algorithms, tables, chart, comparison |
| 3 (days 18-24) | Dynamic arrivals, fairness metrics, generator, best-algorithm report, CSV, tests |
| 4 (days 25-30) | Freeze, documentation, slides, rehearsal, final submission |

If we fall behind we cut in this order: optional items, CSV export, generator types, extra reports. We never cut the core algorithms, the tests, the documentation or our understanding.

## 8. Testing plan

At least 10 documented tests with hand-computed expected values, including: the textbook queue (head 53, queue 98 183 37 122 14 124 65 67; expected FCFS 640, SSTF 236), a single request, a request exactly at the head, duplicate cylinders, an idle gap, a request arriving during a seek, invalid input, and the SSTF starvation case. Sample input files are kept in `/examples`.

## 9. Deliverables

1. `docs/PROPOSAL.md` (this file)
2. Source code in `/src`
3. README with run instructions
4. Documentation in `/docs` (design, OS concepts, user guide, code explanations)
5. Tests and test report in `/tests`
6. AI usage log in `/docs`
7. Presentation slides (PDF)
8. Live demo (3 minutes) with backup screenshots

## 10. References

- Silberschatz, Galvin, Gagne - *Operating System Concepts* (mass-storage structure, disk scheduling).
- Stallings - *Operating Systems: Internals and Design Principles* (disk scheduling).
