# Test Report

**Team:** Process Pioneers (Team 8)  
**Members:** Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)


Run with `make test`. Expected values were calculated by hand.
Textbook example: head 53, disk 0..199, queue 98 183 37 122 14 124 65 67.

| ID | Test | Hand calculation | Expected |
|---|---|---|---|
| T1 | FCFS | 45+85+146+85+108+110+59+2 | 640 |
| T2 | SSTF | 53>65>67>37>14>98>122>124>183 = 12+2+30+23+84+24+2+59 | 236 |
| T3 | SCAN toward 0 | 16+23+14 (to 0) +65+2+31+24+2+59 | 236 |
| T4 | LOOK toward 0 | 16+23 +51+2+31+24+2+59 | 208 |
| T5 | C-SCAN up, jump counted | 146 to 199, jump 199, then 14+23 | 382 |
| T6 | C-LOOK up, jump counted | 130 to 183, jump 169, then 23 | 322 |
| T7 | C-SCAN up, jump not counted | 146 + 0 + 14 + 23 | 183 |
| T8 | C-LOOK up, jump not counted | 130 + 0 + 23 | 153 |
| T9 | SCAN toward 199 | 146 + 162 (199 to 37) + 23 | 331 |
| T10 | LOOK toward 199 | 130 + 146 (183 to 37) + 23 | 299 |
| T11 | Single request at the head | no movement, no waiting | seek 0, wait 0 |
| T12 | Request at head + one at 20, direction L | 53 served first at cost 0, then 53 to 20 | 33 |
| T13 | Idle gap: 60 at t=0, 20 at t=100, head 53 R | FCFS 7+40; SCAN 7+139+179; C-SCAN 7+139+199+20; LOOK ends at 100+40 | 47 / 325 / 365 / end 140 |
| T14 | Arrival during a seek (head 50, 60 at t=0, 52 at t=5) | SSTF finishes seek to 60 (10), then 60 to 52 (8) | first served 60, total 18 |
| T15 | Request appears in front of LOOK head (60 at t=0, 55 at t=5) | head reaches 55 at t=5, then 60 | first served 55, wait 0, total 10 |
| T16 | Two requests at the same cylinder | 53 to 70 = 17, second costs 0 | 17 and 0 |
| T17 | Skipped counts | FCFS never serves a later request first | FCFS max skipped 0, SSTF > 0 |
| T18 | SSTF starvation (100 requests, head 100) | request at 199 arrives first, all 99 later ones are served before it | skipped 99, SSTF max wait > SCAN max wait |
| T19 | Same seed gives same workload | | identical |
| T20 | Validation | cylinder out of range, head out of range, empty queue, negative arrival | all rejected |
| T21 | Input queue is not modified by a run | | unchanged |
| T22 | Workload file does not exist | `loadWorkload` returns an error | rejected |
| T23 | File header with a missing field (`200 53 R`) | header needs 4 values | rejected |
| T24 | Direction `X` in the header | only R or L allowed | rejected |
| T25 | Arrival time is not a number (`10 abc`) | | rejected |
| T26 | Request line with too many values (`10 0 7`) | | rejected |
| T27 | Cylinder 250 on a disk of 200 cylinders (in a file) | range 0..199 | rejected |
| T28 | File with only comments | no header line | rejected |
| T29 | Valid file with comments, blank lines and a missing arrival | 3 requests, first arrival defaults to 0 | loads |
| T30 | Arrival time too big for the program (`99999999999`) | must not be read as 0 | rejected |
| T31 | Return-jump flag other than 0 or 1 (`7`, `-1`, `2x`) | only 0 or 1 allowed | rejected |
| T32 | Header where the disk size is not a number (`abc`) | | rejected |

Result of the last run: **51 / 51 checks passed**.

## Bugs found by validation testing and fixed

| Bug | Found by | Fix |
|---|---|---|
| An arrival time too big for an int was silently read as 0 | Validation test (oversized arrival) | `loadWorkload` now splits each line into words and converts them with a checked `parseInt`; numbers that are too big are rejected (maximum arrival 1,000,000,000) |
| The return-jump flag accepted any number (`7`, `-1`) | Validation test (invalid flag) | The flag must be exactly `0` or `1` |

Both are covered by T30 and T31.

## Manual tests of the menu (wrong input must never crash the program)

Run `./disksim` and type the input shown.

| Input | Expected message |
|---|---|
| Menu choice `abc` | Please enter a number from the menu. |
| Menu choice `99` | Invalid choice. |
| Option 5, 6 or 7 before any data | No workload yet. Use option 1, 2 or 3 first. |
| Direction `Q` | Please type R or L. |
| Request cylinder `999` or `-5` (disk 0..199) | Cylinder must be between 0 and 199. |
| Request `xyz` | Enter numbers only, like: 98 0 |
| Request `37 -4` | Arrival time cannot be negative. |
| Option 1 with a path that does not exist | Error: Cannot open file: ... |
| Press Ctrl+D at a prompt | Program ends quietly |
