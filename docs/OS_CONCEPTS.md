# Operating System Concepts Used

## 1. Disk and seek

A hard disk stores data on circular **tracks**. Tracks with the same number on all platters form a
**cylinder**. To read data the head must move to the right cylinder: this is the **seek**.
Total time for one access = **seek time** + **rotational latency** (waiting until the sector
passes under the head) + **transfer time**. Seek time is the largest part and grows with the
distance travelled, so disk scheduling tries to reduce head movement.

## 2. Algorithms

| Algorithm | Idea | Good | Bad |
|---|---|---|---|
| FCFS | Serve in arrival order | Fair, simple, no starvation | Long, zig-zag head movement |
| SSTF | Always the nearest request | Low total seek, low average wait | Starvation of far requests |
| SCAN | Sweep to one end, then back | Bounded waiting, good under heavy load | Goes to the disk end even when nothing is there; middle cylinders get served more often |
| C-SCAN | Sweep one way, jump back, sweep again | More uniform waiting time | Return jump wastes movement |
| LOOK | SCAN, but turn at the last request | Less movement than SCAN | Same unfairness as SCAN |
| C-LOOK | C-SCAN, but jump only as far as needed | Less movement than C-SCAN | |

## 3. Textbook results (head 53, disk 0..199, queue 98 183 37 122 14 124 65 67)

| Algorithm | Toward 0 first (L) | Toward 199 first (R) |
|---|---|---|
| FCFS | 640 | 640 |
| SSTF | 236 | 236 |
| SCAN | 236 | 331 |
| C-SCAN (jump counted) | 386 | 382 |
| LOOK | 208 | 299 |
| C-LOOK (jump counted) | 326 | 322 |

Without counting the jump: C-SCAN (R) = 183, C-LOOK (R) = 153.

## 4. Starvation

SSTF always picks the nearest request. If new requests keep arriving near the head, a far request
is never the nearest, so it waits until the stream stops. In our `examples/sstf_starvation.txt`
the request at cylinder 199 is skipped by 99 later requests and waits 301 time units, while SCAN
serves everything within 200. SSTF still has the lowest *average* wait. Efficiency and fairness
can disagree, which is why the best-algorithm report looks at both.

## 5. Viva questions and short answers

- **Why does SCAN go to the disk end but LOOK stop at the last request?** SCAN is defined as a full
  sweep of the disk surface; it does not look at the queue ahead. LOOK checks whether any request
  is still in front and reverses early, so it moves less.
- **Why is C-SCAN more uniform?** Requests at the edge are served after at most one full sweep.
  In SCAN, requests near the middle are passed twice per cycle, edge requests only once.
- **Why can SSTF starve a request?** It is greedy: only the distance to the current head matters,
  not how long a request has waited.
- **How do we handle direction changes?** `dir` is +1 or -1. SCAN flips it at the disk ends,
  LOOK flips it when `anyAhead()` is false, C-SCAN/C-LOOK never flip it and jump instead.
- **Seek time vs rotational latency?** Seek = moving the head to the cylinder. Rotational latency =
  waiting for the sector to rotate under the head.
- **How does the simulation clock decide which requests are in the queue?** At every round the
  requests with `arrival <= clock` are added; if the queue is empty the clock jumps to the next arrival.
- **Why does disk scheduling matter less for SSDs?** An SSD has no moving head and no rotation:
  access time does not depend on the previous position, so reordering to reduce seek distance
  gives little. SSDs use other optimisations (parallel flash channels, wear levelling).
- **Why does the best algorithm change with the workload?** Heavy clustered load favours SSTF/LOOK
  for movement, but long streams near the head make SSTF starve far requests; SCAN-type
  algorithms keep the worst-case wait bounded.

## 6. SSD vs HDD (short note)

| | HDD | SSD |
|---|---|---|
| Moving parts | Platters and head | None |
| Position dependence | High (seek + rotation) | Almost none |
| Value of seek-minimising scheduling | High | Low |
| Simple schedulers (FIFO-like, "none") | Not enough | Often enough |
