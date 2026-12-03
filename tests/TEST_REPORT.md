# Test Report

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

Result of the last run: **36 / 36 checks passed**.
