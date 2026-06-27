# OS Scheduler — Non-Preemptive Ranking Scheduling

A CPU scheduling simulator implementing a non-preemptive ranking-based algorithm in C++.

## Algorithm

Processes are selected for execution based on the following priority order:
1. **Rank** — lower rank value runs first
2. **Arrival time** — earlier arrival breaks rank ties
3. **Input order** — original file position breaks arrival ties

The scheduler is non-preemptive: once a process starts, it runs to completion.

## Input Format

File: `in.txt`

```
N
<name> <arrival_time> <processing_time> <rank>
...
```

- `N` — number of processes
- Fields are tab-separated
- Values can be up to 100,000,000

## Output Format

File: `out.txt`

```
<name>: (response=<val>, turnaround=<val>, delay=<val>)

...
<execution_order>
```

**Metrics:**
- **Response time** — time from arrival to first CPU access
- **Turnaround time** — time from arrival to completion
- **Delay** — turnaround time minus processing time

## Sample

**in.txt**
```
5
A 0 3 3
C 4 4 4
B 2 6 6
D 6 5 5
E 8 2 2
```

**out.txt**
```
A: (response=0, turnaround=3, delay=0)

B: (response=1, turnaround=7, delay=1)

E: (response=1, turnaround=3, delay=1)

C: (response=7, turnaround=11, delay=7)

D: (response=9, turnaround=14, delay=9)

ABECD
```

## Build & Run

```bash
g++ -o scheduler assignment1.cpp
./scheduler
```

Ensure `in.txt` is in the same directory. Output is written to `out.txt`.

## Tech

C++ · STL (`vector`, `sort`, `fstream`)

## Course

CPE 473 — Operating Systems  
Computer Engineering Department, Jordan University of Science and Technology
