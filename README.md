# Smart Hospital Operating System Simulator

OS Lab project (C++17, standard library only). A hospital is modelled as an operating system:
patients = processes, doctors = CPUs, beds / ventilators / X-ray = limited resources.

It implements FCFS, SJF, SRTF, Priority (non-preemptive and preemptive) and Round Robin scheduling,
plus the Banker's Algorithm for deadlock avoidance, with event log, text Gantt chart and statistics.

## Build and run

```
g++ -std=c++17 -O2 -o hospital src/*.cpp
./hospital            (Windows: hospital.exe)
```
or simply `make` (needs make). Useful menu options: 9 = Banker's demo (OFF vs ON), 7 = compare all algorithms.

## Project structure and owners

| File | Module | Owner |
|---|---|---|
| `src/scheduler.cpp/.h` | Scheduler Module + Queue Manager (all 6 algorithms, preemption, ready queue) | Muhammad Sami |
| `src/banker.cpp/.h` | Resource Manager + Banker's Algorithm (safety + request algorithm) | Zaheer Jafar |
| `src/generator.cpp/.h`, `src/main.cpp` | Patient Generator, input, console menu | Usman Ahmad |
| `src/display.cpp/.h` | Statistics and Display (metrics, Gantt chart, comparison table) | [4th member] |

See `WORK_DIVISION.md` for what each member must explain. Process documents are in `docs/`.
| `src/common.h`, `src/common.cpp` | Shared types (Patient, Config, Result) | whole group, change rarely |

How the modules talk: `main` calls `display` (`runOne`, `compareAll`), which calls `simulate()` in
`scheduler`. The scheduler asks `banker` for resources (`ensureResources`) and hands the finished
`Result` to `display` for the statistics.
