# User Guide

**Team:** Process Pioneers (Team 8)  
**Members:** Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)


## 1. Build and start (Ubuntu / WSL2)

```bash
sudo apt install build-essential make      # only once
make                                       # builds ./disksim and ./sim_test
./disksim
```

## 2. Menu

```
 1) Load workload from file
 2) Enter workload manually
 3) Generate random workload
 4) Show current workload
 5) Run one algorithm (table + head path chart)
 6) Compare all algorithms
 7) Best-algorithm report
 8) Export results to CSV
 9) Toggle C-SCAN/C-LOOK return jump counting
10) Save current workload to file
 0) Exit
```

Options 5 to 8 and 10 need a workload first (option 1, 2 or 3). Press Enter at a prompt that shows
`[value]` to keep that default value.

## 3. Typical session

1. `1`, then `examples/textbook.txt`
2. `4` to look at the data
3. `5`, then `3` (SCAN): per-request table, service order, head-path chart
4. `6`: comparison table (`*` marks the best value in each column)
5. `7`: best-algorithm report
6. `8`, then `myrun`: creates `myrun_summary.csv` and `myrun_requests.csv`

## 4. Entering data by hand (option 2)

Disk size, head position and direction are asked first, then the number of requests, then one
line per request: `cylinder arrival` (the arrival time may be left out and is then 0).
Example: `98 0`, `183 12`, `37`.

## 5. Generating a workload (option 3)

| Type | What it creates |
|---|---|
| uniform | random cylinders, random arrival times |
| clustered | cylinders gather around three hot areas |
| sequential | cylinders increase step by step |
| starvation | a request at the last cylinder plus a long stream of requests near the head (use 100 requests, head 100, direction R) |

The same seed always creates the same workload. "Arrival times spread over 0.." sets the time range.

## 6. Input file format

```
# disk head direction countJump      <- first line: direction R or L, countJump 1 or 0
200 53 L 1
# cylinder arrival                   <- one line per request, arrival is optional
98 0
183 0
```

Lines starting with `#` and empty lines are ignored.

## 7. Reading the output

| Column | Meaning |
|---|---|
| Req | request number (order in the file) |
| Cyl | requested cylinder |
| Arrival | time the request entered the queue |
| Served@ | time the head reached it |
| Wait | Served@ - Arrival |
| Seek | cylinders moved since the previous request |
| Skipped | requests served before it that arrived after it |

In the comparison table: TotalSeek, AvgSeek, AvgWait, MaxWait, WaitSD (standard deviation of waits),
MaxSkip, TotSkip (largest and total skipped count).

## 8. CSV files

`<name>_summary.csv`: algorithm, total_seek, avg_seek, avg_wait, max_wait, wait_stddev,
total_skipped, max_skipped, end_time.
`<name>_requests.csv`: algorithm, request_id, cylinder, arrival, served_at, wait, seek, skipped.

## 9. Example files

| File | Shows |
|---|---|
| `examples/textbook.txt` | Standard textbook queue, all arrive at time 0 |
| `examples/idle_gap.txt` | Head idles until a late request arrives |
| `examples/dynamic.txt` | Requests arrive while the head is moving |
| `examples/sstf_starvation.txt` | SSTF starvation (run option 7 and read the starvation signal) |

## 10. Common messages

| Message | Meaning |
|---|---|
| `Error: Cannot open file: ...` | wrong path; run from the project folder |
| `Line N: header must be: disk head R\|L 1\|0` | first line of the file has the wrong format |
| `Request N: cylinder X is outside the disk range` | cylinder must be between 0 and disk size - 1 |
| `No workload yet` | load, enter or generate data first |
| `Line N: return-jump flag must be 0 or 1` | the last value of the first line must be 0 or 1 |
| `Line N: arrival must be a whole number up to 1000000000` | arrival is not a number, or too big |
