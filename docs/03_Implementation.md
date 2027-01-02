# 3. Implementation

## 3.1 Technology and tools

| Item | Choice |
|---|---|
| Language | C++17, standard library only (no external libraries, no other language) |
| Compiler | g++ (GCC) or MinGW |
| Build | `g++ -std=c++17 -O2 -Wall -Wextra -o hospital src/*.cpp` or `make` |
| Version control | Git and GitHub, one branch per member, pull requests |
| Interface | Console menu, text Gantt chart |

## 3.2 Build and run

```
g++ -std=c++17 -O2 -Wall -Wextra -o hospital src/*.cpp
./hospital            (Windows: hospital.exe)
```

Useful menu options: 9 = Banker's demo (OFF vs ON), 7 = compare all algorithms, 6 = run one algorithm with the event log.

## 3.3 Source layout

```
src/
  common.h / common.cpp       shared types and name tables
  scheduler.h / scheduler.cpp simulate(): ready queue and all 6 algorithms
  banker.h / banker.cpp       safety algorithm, request algorithm, release
  display.h / display.cpp     statistics, log, Gantt chart, comparison table
  generator.h / generator.cpp random / manual / demo patients, validated input
  main.cpp                    console menu
```

## 3.4 Where each requirement is implemented

| Function | File | What it does |
|---|---|---|
| `simulate()` | scheduler.cpp | Tick loop with the six steps (admission, resource check, preemption, dispatch, deadlock check, execute) |
| `key()` (inside `simulate`) | scheduler.cpp | Ordering key that makes FCFS / SJF / SRTF / Priority different |
| `isSafeState()` | banker.cpp | Banker's safety algorithm (`Work`, `Need <= Work`, safe sequence) |
| `requestResources()` | banker.cpp | Request algorithm: check `Available`, trial allocation, rollback if unsafe |
| `ensureResources()` | banker.cpp | Two-step request: half of `Max` at admission, the rest at half treatment |
| `releaseResources()` | banker.cpp | Return all resources at discharge |
| `computeStatistics()` | display.cpp | Waiting, turnaround, response, utilization, throughput |
| `printGantt()`, `printStats()`, `printLog()` | display.cpp | Text output of one run |
| `compareAll()`, `runOne()`, `bankerDemo()` | display.cpp | Comparison table, one run, Banker's OFF vs ON demo |
| `generateRandom()` | generator.cpp | Severity probabilities, burst by severity, random `Max` resources, seed |
| `manualEntry()`, `loadDemo()`, `readInt()` | generator.cpp | Manual input, deadlock demo scenario, validated input |
| `main()` | main.cpp | Menu loop |

## 3.5 Key implementation details

**One engine, six algorithms.** Only the sort key changes:

```cpp
case SJF:  return {p.burst, p.arrival, p.id};
case SRTF: return {p.remaining, p.arrival, p.id};
case PRIO_NP: case PRIO_P: return {p.sev, p.arrival, p.id};
default:   return {p.arrival, p.id, 0};      // FCFS (Round Robin keeps FIFO order)
```

**Preemption.** For SRTF and preemptive Priority, the worst running patient is compared with the best ready patient;
if the ready patient has a smaller key and its resources can be granted, it takes the doctor and the victim goes back to the ready queue.

**Banker's request.** A request is granted only if it fits in `Available` and the state after the trial allocation is safe; otherwise
the allocation is rolled back and the patient waits (counted once as "unsafe request held back").

**Statistics.** `simulate()` collects the busy time and bed usage and calls `computeStatistics()` at the end.

## 3.6 Coding conventions

- Header guard `#pragma once`; every file starts with a one-line comment naming its module and owner.
- Headers use `std::` names; `using namespace std;` only in `.cpp` files.
- Each member edits only their own files; `common.h` changes are announced to the group first.
- Every change is built with `-Wall -Wextra` before commit.

## 3.7 Incremental development

| Increment | Content |
|---|---|
| 1 | Shared data structures, patient generator, basic simulation loop with FCFS |
| 2 | SJF, SRTF, Priority (non-preemptive and preemptive), Round Robin |
| 3 | Resource manager and Banker's Algorithm (safety + request) |
| 4 | Statistics, Gantt chart, comparison table |
| 5 | Menu, deadlock demo scenario, integration testing |
| 6 | Experiments, final report, slides |

## 3.8 How to add a new algorithm

1. Add a name to the `Algo` enum in `common.h` and to `ALGO_NAME` in `common.cpp`.
2. Add a `case` with its ordering key in `key()` in `scheduler.cpp`.
3. If it is preemptive, include it in the `preemptive` condition.
4. The menu and the comparison table pick it up automatically.
