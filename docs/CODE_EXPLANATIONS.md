# Code Explanations

**Team:** Process Pioneers (Team 8)  
**Members:** Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)




Textbook example used everywhere: **disk 0..199, head 53, queue 98 183 37 122 14 124 65 67**.

---

## 0. Big picture: what happens in one run

1. `main.cpp` shows the menu and gets a **workload** (disk size, head, direction, list of requests with arrival times) from a file, from the keyboard, or from the generator. `input.cpp` checks the data.
2. For an algorithm, `main.cpp` calls `simulate(algorithm, requests, config)` in `simulator.cpp`.
3. `simulate` runs a **clock**. At every step it adds the requests that have arrived, serves the ones at the head position, and asks the algorithm file (`fcfs.cpp` ... `clook.cpp`) where the head moves next.
4. It records, for every served request, when it was served, how long it waited, and how far the head moved.
5. `metrics.cpp` computes averages, maximum wait and the skipped counts.
6. `report.cpp` prints tables, the head-path chart and the comparison table. `best_report.cpp` writes the report text. `csv_export.cpp` saves the numbers.

```
main.cpp -> input.cpp / generator.cpp
         -> simulator.cpp -> fcfs.cpp, sstf.cpp, scan.cpp, cscan.cpp, look.cpp, clook.cpp
                          -> metrics.cpp
         -> report.cpp, best_report.cpp, csv_export.cpp
```

---

## 1. src/types.h

**Role:** the structs and function declarations shared by all files. Every `.cpp` includes it.

| Line / item | Explanation |
|---|---|
| `#ifndef TYPES_H ... #endif` | Include guard: the file is read only once even if included twice |
| `struct Request { id; cylinder; arrival; }` | One disk request. `arrival` = time unit when it enters the queue |
| `struct Served` | One request after it is served: `time` (when the head reached it), `wait = time - arrival`, `seek` (cylinders moved since the previous served request), `skipped` (explained in metrics.cpp) |
| `struct Config { disk; head; dir; countJump; }` | `disk` = number of cylinders (0..disk-1). `dir` = +1 (right) or -1 (left). `countJump` = does the C-SCAN/C-LOOK return jump count as seek distance |
| `struct Workload` | A `Config` plus the list of requests |
| `struct Result` | Everything about one algorithm run: `order` (list of `Served`), `path` (points for the chart), `totalSeek`, `endTime`, `avgSeek`, `avgWait`, `waitStdDev`, `maxWait`, `totalSkipped`, `maxSkipped` |
| `enum class Algo` | The six algorithms. `enum class` means they are written `Algo::SCAN` and cannot be mixed with plain ints |
| function declarations | They tell every file what `simulate`, `computeMetrics`, `printResult`, ... look like; the bodies are in other files |

**Member:** Fayeeza Tabassum Chowdhury

---

## 2. src/policies.h

**Role:** declares the six functions that decide where the head moves next, plus one helper.

All six have the same parameters:

```cpp
int moveXXX(const std::vector<Request>& p, int& pos, int& dir, const Config& c);
```

| Parameter | Meaning |
|---|---|
| `p` | Pending requests: already arrived, not served yet. Never empty, none at the head position, oldest first |
| `pos` | Current head cylinder. The function **changes** it (`&` = reference) |
| `dir` | Current direction +1/-1. Changed when the head turns |
| `c` | Disk size and `countJump` |
| return value | The **cost** of the move (time units = cylinders) |

Because the signature is identical, `simulator.cpp` can call any of them from one `switch`.

**`anyAhead(p, pos, dir)`:** true if some pending request is in front of the head.

```cpp
if ((r.cylinder - pos) * dir > 0) return true;
```

`r.cylinder - pos` is positive for a request on the right, negative on the left. Multiplying by `dir` flips the sign when the head moves left, so "greater than 0" always means "in front". Example: head 53, `dir = -1`, request 37: `(37-53) * -1 = 16 > 0` -> in front. Request 98: `(98-53) * -1 = -45` -> behind.

**Member:** Fayeeza Tabassum Chowdhury

---

## 3. src/simulator.cpp  (the clock)

**Role:** runs one algorithm on a workload with arrival times. It contains **no algorithm logic**, only the clock.

### `algoName(Algo a)`
Returns the text name ("SCAN", "C-LOOK", ...) with a `switch`.

### `allAlgos()`
Returns the list of all six algorithms. `static const vector` is created once and reused. `main.cpp` loops over it to run every algorithm.

### `moveHead(...)`
A `switch` that calls `moveFCFS`, `moveSSTF`, ... according to `a`.

### `addPath(path, v)`
Adds cylinder `v` to the chart path unless it is already the last point (no duplicates).

### `simulate(a, reqs, cfg)`
`reqs` is passed **by value**, so the caller's list is never changed. Step by step:

| Code | Explanation |
|---|---|
| `stable_sort(... arrival ...)` | Sort by arrival time. `stable` keeps the file order for equal arrivals (so ids stay in order) |
| `Result res; res.name = ...; res.disk; res.head` | Start an empty result |
| `vector<Request> pending;` | The queue: requests that have arrived but are not served |
| `size_t next = 0` | Index of the first request that has not arrived yet |
| `int t = 0` | The clock |
| `pos = cfg.head, dir = cfg.dir` | Current head position and direction |
| `moved = 0` | Cylinders moved since the last served request (becomes `seek`) |
| `res.path.push_back(pos)` | The chart starts at the head position |

The main loop `while (res.order.size() < n)` repeats until every request is served. One round:

1. **Arrivals**
   `while (next < n && reqs[next].arrival <= t) pending.push_back(reqs[next++]);`
   Every request whose arrival time is not later than the clock joins the queue. **This single line is the dynamic-arrival rule.**
2. **Serve at the head position**
   The `for` loop looks at every pending request. If `pending[i].cylinder == pos`, it is served: a `Served` entry is stored with `time = t`, `wait = t - arrival`, `seek = moved`; then `moved = 0` and the request is erased. When an element is erased, `i` is **not** increased (the next element moved into position `i`); otherwise `i++`. Several requests at the same cylinder are all served in the same round; only the first has a non-zero `seek`.
3. **Finished?** `if (res.order.size() == n) break;`
4. **Idle gap:** `if (pending.empty()) { t = reqs[next].arrival; continue; }`
   Nothing to do: the head stays where it is and the clock jumps to the next arrival. (`next < n` is guaranteed: if nothing is pending and requests remain, one has not arrived yet.)
5. **Move:** `cost = moveHead(...)`, then `t += cost; moved += cost; res.totalSeek += cost;`
   If the direction changed, the old position is added to the path (a turning point). If the head jumped (`abs(pos - oldPos) != 1` without a turn), both ends of the jump are added.

After the loop: `res.endTime = t; computeMetrics(res);`.

### Hand trace: `examples/idle_gap.txt` with FCFS (head 53, requests 60@0 and 20@100)

| Round | Clock | Action |
|---|---|---|
| 1 | 0 | Request 60 arrived. Head 53 != 60. FCFS moves to 60, cost 7, clock 7 |
| 2 | 7 | Nothing new. Head is at 60: request served (wait 7, seek 7) |
| 3 | 7 | Queue empty: clock jumps to 100 (idle gap) |
| 4 | 100 | Request 20 arrives. FCFS moves 60 -> 20, cost 40, clock 140 |
| 5 | 140 | Served: wait 140 - 100 = 40, seek 40. Total seek 47, end time 140 |

**Member:** Fayeeza Tabassum Chowdhury

---

## 4. src/fcfs.cpp  (First Come First Served)

```cpp
int moveFCFS(const vector<Request>& p, int& pos, int&, const Config&)
{
    int target = p[0].cylinder;
    int cost = abs(target - pos);
    pos = target;
    return cost;
}
```

- `p[0]` is the **oldest** pending request, because the queue keeps arrival order.
- The head goes there in **one move**. `cost = abs(target - pos)` (`abs` because the head may move left; a distance is never negative).
- Unused parameters (`dir`, `Config`) have no name so the compiler does not warn.
- Textbook: 53 -> 98 costs 45, 98 -> 183 costs 85, ... total **640**.
- No sorting, so no starvation, but a lot of zig-zag movement.

**Member:** Fayeeza Tabassum Chowdhury

---

## 5. src/sstf.cpp  (Shortest Seek Time First)

```cpp
int target = p[0].cylinder;
for (const auto& r : p)
    if (abs(r.cylinder - pos) < abs(target - pos)) target = r.cylinder;
```

- Start with the oldest request as the best, then look at all pending requests and keep the one with the smallest distance.
- The comparison is strictly `<`, so on a **tie the earlier request wins** (it comes first in `p`). This is our tie-break rule.
- Then move there in one move, like FCFS.
- Textbook: from 53 the nearest is 65 (12), then 67 (2), 37 (30), 14 (23), 98 (84), 122 (24), 124 (2), 183 (59): total **236**.
- **Greedy:** only the current distance counts, not the waiting time. New requests near the head can keep a far request waiting (starvation).

**Member:** Fayeeza Tabassum Chowdhury

---

## 6. src/scan.cpp  (SCAN, the elevator)

```cpp
if (pos + dir < 0 || pos + dir >= c.disk) dir = -dir;
pos += dir;
return 1;
```

- The head moves **one cylinder** per call. The simulator serves any request the head reaches.
- If the next step would leave the disk (below 0 or at/above `disk`), the direction is reversed first.
- So the head always goes **to the disk end** before turning, even if no request is there.
- Example (dir = -1): head goes 53, 52, ..., 37 (served), ..., 14 (served), 0. At 0, `pos + dir = -1 < 0`, so `dir` becomes +1 and the head moves to 1, then upward serving 65, 67, ... Total **236**.

**Member:** Fayeeza Tabassum Chowdhury

---

## 7. src/cscan.cpp  (Circular SCAN)

```cpp
if (pos + dir < 0 || pos + dir >= c.disk) {
    pos = (dir > 0) ? 0 : c.disk - 1;
    return c.countJump ? c.disk - 1 : 0;
}
pos += dir;
return 1;
```

- Moves one cylinder at a time in **one direction only**.
- At the end of the disk it does not turn. It **jumps** to the other end (`0` if it was going right, `disk-1` if going left).
- The jump costs `disk - 1` if `countJump` is true, otherwise 0 (our convention, listed in `docs/DESIGN.md`).
- Textbook, going right with the jump counted: 53 -> 199 is 146, jump 199, then 0 -> 14 -> 37 is 37: total **382**. Not counted: **183**.
- Why it is used: waiting times are more uniform, because every request is reached after at most one sweep plus the return.

**Member:** Fayeeza Tabassum Chowdhury

---

## 8. src/look.cpp

```cpp
if (!anyAhead(p, pos, dir)) dir = -dir;
pos += dir;
return 1;
```

- Like SCAN, but before every step it asks: "is any pending request in front of me?" If not, it turns.
- So the head turns at the **last request**, not at the disk end.
- Example (dir = -1): after serving 14 nothing is on the left, so `dir` flips and the head goes up to 65, ... 183. Total **208** (SCAN: 236).

**Member:** Tafhima Murshed Adri

---

## 9. src/clook.cpp  (Circular LOOK)

```cpp
if (!anyAhead(p, pos, dir)) {
    int target = p[0].cylinder;
    for (const auto& r : p)
        if ((r.cylinder - target) * dir < 0) target = r.cylinder;
    int cost = c.countJump ? abs(pos - target) : 0;
    pos = target;
    return cost;
}
pos += dir;
return 1;
```

- While something is in front, it moves one cylinder at a time in the same direction.
- When nothing is in front, it **jumps** to the pending request that is **farthest in the opposite direction** (the start of the next sweep) and continues in the same direction.
- `(r.cylinder - target) * dir < 0` means "r lies further back than target". Going right (`dir = +1`) this finds the **smallest** cylinder; going left it finds the largest.
- Textbook, going right: 53 -> 183 is 130, jump 183 -> 14 is 169, then 14 -> 37 is 23: total **322** (counted) or **153** (not counted).

**Member:** Tafhima Murshed Adri

---

## 10. src/metrics.cpp

`computeMetrics(Result& r)` fills in the fairness numbers after a run.

1. **Skipped.** For each served request `b` (position `i`), count the requests `a` served **before** it (`j < i`) that **arrived after** it:
   `a.arrival > b.arrival || (a.arrival == b.arrival && a.id > b.id)`. The second part decides ties: for the same arrival time the larger id counts as later.
   Example: arrival order A, B, C; served C, A, B. C: 0. A: C arrived later and was served first -> 1. B: -> 1. Total 2, maximum 1.
2. **Wait** statistics: `sumWait`, `maxWait`, `totalSkipped`, `maxSkipped` in one loop.
3. `avgSeek = totalSeek / n`, `avgWait = sumWait / n`.
4. **Standard deviation** of the waits: `sqrt(sum((wait - avg)^2) / n)`. A big value means unequal waiting.

**Member:** Fayeeza Tabassum Chowdhury

---

## 11. src/report.cpp

| Function | What it does |
|---|---|
| `printResult` | Table of requests (Req, Cyl, Arrival, Served@, Wait, Seek, Skipped) using `setw` for aligned columns; the service order line `head -> cylinder (seek)`; totals, averages, maximum wait, std-dev, skipped, finish time |
| `printChart` | One row per point of the head path. `col = cylinder * 50 / (disk - 1)` scales the cylinder to 0..50 characters; the row is that many spaces then `*`. After the first row it prints the move, e.g. `(-16)` |
| `cell(v, best, prec)` | Formats a number and adds `*` when it equals the best value of its column |
| `minOf(all, f)` | Template + lambda: finds the smallest value of any metric over all results (`f` is a small function that picks which metric) |
| `printComparison` | Finds the best (smallest) value for each column, then prints one row per algorithm with `*` on the best values |

`long long` in the column calculation avoids overflow for large disks.

**Member:** Tafhima Murshed Adri

---

## 12. src/best_report.cpp

`bestReport(all)` returns the report text. All numbers and names come from the results.

1. `anyArrivals` checks whether any request arrives after time 0 (`dyn`).
2. **Fairness value:** longest wait (`maxWait`) if requests arrive over time; otherwise the maximum skipped count. (If all arrive at 0, a request's wait is just its finishing time, which says nothing about fairness.)
3. Three pointers are found in one loop: `eff` (lowest total seek), `fa` (lowest fairness value, ties broken by lower seek), `worst` (highest fairness value).
4. **Verdict:** if `eff` is also the fairest, the report says so. Otherwise it names both, shows both values and the extra head movement of the fair one in percent: `100 * (fa.seek - eff.seek) / eff.seek`.
5. **Starvation signal:** for each algorithm `worst case / average` (maximum wait / average wait, or maximum skipped / average skipped). The largest ratio is reported when it is at least 3. Example: SSTF with average wait 6.0 and worst 301.0.

**Member:** Tafhima Murshed Adri

---

## 13. src/input.cpp

- **`validateWorkload`** returns `""` when the data is fine, otherwise a message: disk size 1..1,000,000, head inside the disk, direction +1/-1, queue not empty, at most 100,000 requests, every cylinder inside the disk, no negative arrival.
- **`loadWorkload`** reads the file **line by line** with `getline`. Blank lines and lines starting with `#` are skipped. The first real line is the header `disk head R|L 1|0`; every other line is `cylinder [arrival]`. `istringstream` splits a line into numbers. If a number is missing or wrong, or there is extra text (`ss >> extra`), it returns an error that names the **line number**. The result is copied to `w` only after the whole file passed `validateWorkload`, so a bad file never damages the current data.
- If arrival is missing, `ss.eof()` is true after the failed read, so it defaults to 0; if it is present but not a number, `ss.eof()` is false and it is an error.
- **`saveWorkload`** writes the same format.

**Member:** Tafhima Murshed Adri

---

## 14. src/generator.cpp

- `nextRand` is a small **linear congruential generator**: `s = s * 1664525 + 1013904223`. The same seed always gives the same numbers on every computer, so workloads are repeatable.
- `generateWorkload(kind, n, disk, head, seed, spread)`:

| Kind | Cylinders | Arrival times |
|---|---|---|
| uniform | random over the disk | random in 0..spread |
| clustered | around 3 centres (disk/5, disk/2, 4*disk/5), +-10 | random in 0..spread |
| sequential | start from `seed % disk`, then +2 each request | evenly spread |
| starvation | first request at the last cylinder (arrival 0), the others within 2 cylinders of the head | every 2 time units |

- `clampInt` keeps values inside 0..disk-1.
- The starvation kind with 100 requests, head 100, direction R makes SSTF serve the far request last (it waits 301 time units, SCAN's maximum is 200).

**Member:** Tafhima Murshed Adri

---

## 15. src/csv_export.cpp

`exportCsv(base, all, err)` opens two files and writes comma-separated lines:
`<base>_summary.csv` (one row per algorithm) and `<base>_requests.csv` (one row per served request). It returns false with a message if a file cannot be opened. The files open in Excel or LibreOffice.

**Member:** Tafhima Murshed Adri

---

## 16. src/main.cpp

**Input helpers**
- `ask(prompt)`: prints the prompt, reads a whole line, trims spaces. At end of input it exits quietly.
- `toInt(s, v)`: converts text to an int with `strtol`; returns false for empty text, letters, or absurd values.
- `askInt(prompt, lo, hi, def)`: repeats until a number in range is typed; pressing Enter keeps the default shown in `[ ]`.
- `askDir(def)`: accepts R/r/L/l.
- `askConfig(c)`: asks disk size, head, direction.

**Menu actions**
- `showWorkload` prints the configuration and the requests as `id:cylinder@arrival`.
- `manualEntry` works on a **copy** `t` and only replaces the real workload if `validateWorkload` passes. Each request line is split at the first space; cylinder and arrival are converted with `toInt`.
- `loadFromFile` calls `loadWorkload`.
- `generate` asks for the type, configuration, count, seed and spread, then calls `generateWorkload`.
- `runAll` runs the six algorithms and returns six `Result`s.

**`main()`:** keeps `Workload w` and `loaded`. The loop prints the menu, reads the choice with `toInt`, and handles it: 1-3 get data, 4 shows it, 5 runs one algorithm (table + chart), 6 comparison, 7 comparison + best report, 8 CSV, 9 toggles `countJump`, 10 saves the workload, 0 exits. Options 5-8 and 10 need a workload first. Wrong input only prints a message.

**Member:** Tafhima Murshed Adri

---

## 17. src/test_sim.cpp

- `check(name, got, expected)` counts the test, prints PASS or FAIL.
- `book()` builds the textbook queue with all arrivals 0.
- Tests T1-T10: totals for every algorithm and direction, with and without the jump. T11-T16: single request, request at the head, idle gap, arrival during a seek, request appearing in front of LOOK, duplicates. T17-T18: skipped counts and SSTF starvation. T19-T21: generator repeatability, validation, input not modified.
- The program returns 0 only if every check passed, so `make test` shows success or failure.
- Hand calculations of the expected values are in `tests/TEST_REPORT.md`.

**Member:** Fayeeza Tabassum Chowdhury

---

## 18. Makefile

- `CXXFLAGS = -std=c++17 -Wall -Wextra`: C++17 and extra warnings.
- `ALGOS` and `ENGINE` list the `.cpp` files that are compiled together with `main.cpp` or `test_sim.cpp`.
- `make` builds `disksim` and `sim_test`; `make test` runs the tests; `make clean` deletes the built files; `make legacy` builds the first version.
- Command lines in a Makefile must start with a **TAB** character.

**Member:** Tafhima Murshed Adri

---

## 19. legacy/ (first version)

`algorithms.h`, `FCFS.cpp`, `SSTF.cpp`, `SCAN.cpp`, `CScan.cpp`, `LOOK.cpp`, `CLOOK.cpp`, `main.cpp`.
Fixed queue, no arrival times. Each algorithm function splits the queue into requests below and above the head, sorts them, and prints the movement itself. Paste your own explanation of FCFS and SSTF here. With all arrival times 0, the new simulator gives the same totals (FCFS 640, SSTF 236).

**Member:** Fayeeza Tabassum Chowdhury, Tafhima Murshed Adri
