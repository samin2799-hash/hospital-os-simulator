# 2. Design and Architecture

## 2.1 Architecture overview

The program is a modular console application. `main` (menu) uses `generator` to create patients and
`display` to run and print simulations. `display` calls `simulate()` in `scheduler`. The scheduler asks
`banker` for resources and hands the finished `Result` to `display` for the statistics. All modules share the
types in `common.h`.

```mermaid
flowchart TD
    main["main.cpp - console menu"] --> gen["generator - patients, input"]
    main --> disp["display - run, print, compare"]
    disp --> sched["scheduler - simulate()"]
    sched --> bank["banker - Banker's Algorithm"]
    sched -->|"Result"| disp
    common["common.h - Patient, Config, Result"] -.-> main
    common -.-> gen
    common -.-> disp
    common -.-> sched
    common -.-> bank
```

## 2.2 Modules

| Module | Files | Responsibility |
|---|---|---|
| Shared types | `common.h`, `common.cpp` | `Patient`, `Config`, `Result`, algorithm and severity names |
| Scheduler + Queue Manager | `scheduler.h/.cpp` | Ready queue, six scheduling algorithms, preemption, context switches, deadlock detection |
| Resource Manager + Banker's | `banker.h/.cpp` | Available / Allocation tracking, safety algorithm, resource-request algorithm, release |
| Statistics and Display | `display.h/.cpp` | Metrics, event log, Gantt chart, comparison table, Banker's demo |
| Patient Generator + Menu | `generator.h/.cpp`, `main.cpp` | Random / manual / demo patients, validated input, menu loop |

## 2.3 Data design

| Structure | Important fields | OS meaning |
|---|---|---|
| `Patient` | `id`, `arrival`, `burst`, `sev`, `maxR`, `alloc`, `remaining`, `start`, `finish`, `phase`, `state`, `qUsed` | Process control block (PCB) |
| `Vec` | `std::array<int,3>` (beds, ventilators, X-ray) | Resource vector |
| `Config` | `doctors`, `total`, `quantum`, `banker` | System configuration |
| `Result` | `pts`, `gantt`, `log`, metrics | Output of one simulation run |

Patient states: 0 not arrived, 1 ready, 2 running, 4 done.

## 2.4 Simulation engine (one time tick)

```mermaid
flowchart TD
    A["1 Admission: arrived patients join the ready queue"] --> B["2 Running patients ask for the rest of their resources"]
    B --> C["3 Preemption (SRTF and Priority preemptive only)"]
    C --> D["4 Dispatch: idle doctors take the best ready patient whose request is granted"]
    D --> E["5 Deadlock check"]
    E --> F["6 Execute one time unit, discharge finished patients, Round Robin quantum"]
    F --> A
```

## 2.5 Scheduling design

All algorithms use the same engine. They differ only in the ordering key used by `key()` to sort the ready queue.

| Algorithm | Ordering key | Preemptive |
|---|---|---|
| FCFS | arrival time | No |
| SJF | treatment time (burst) | No |
| SRTF | remaining time | Yes |
| Priority (non-preemptive) | severity (1 = Emergency first) | No |
| Priority (preemptive) | severity | Yes: an emergency takes a doctor from the worst running patient |
| Round Robin | pure FIFO order | Quantum expiry sends the patient to the back of the queue |

Ties are broken by arrival time and then patient ID.

## 2.6 Banker's Algorithm design

Data kept per patient: `Max` (declared maximum), `Allocation` (held now), `Need = Max - Allocation`.
System-wide: `Available` (free beds, ventilators, X-ray machines).

**Two-step request.** A patient requests half of its `Max` (rounded up) at admission and the remaining `Need` when half of
the treatment is done. Two patients that each hold half and wait for the other half would deadlock, which the demo shows.

**Safety algorithm** (`isSafeState`):
1. `Work = Available` (after the trial allocation).
2. Find a ready/running patient not yet finished whose `Need <= Work`.
3. Assume it finishes: `Work = Work + Allocation`, mark it finished. Repeat step 2.
4. The state is safe if every patient can be marked finished.

**Resource-request algorithm** (`requestResources`):
1. If the request is zero, grant it.
2. If the request is larger than `Available`, the patient waits.
3. Make a trial allocation (`Available -= request`, `Allocation += request`).
4. If Banker's is ON and the state is unsafe, roll back and hold the request back; otherwise grant it.

**Deadlock detection.** If no patient is running, patients are waiting and nobody is still to arrive, the run stops with a deadlock message.

## 2.7 Statistics design

| Metric | Formula |
|---|---|
| Waiting time | finish - arrival - burst |
| Turnaround time | finish - arrival |
| Response time | start - arrival |
| Emergency response | average response of severity-1 patients |
| Doctor utilization | busy doctor-ticks / (doctors x total time) x 100 |
| Bed utilization | bed-ticks held / (beds x total time) x 100 |
| Throughput | patients treated / total time |

## 2.8 Interface design

```
 1. Configure doctors / beds / equipment / quantum
 2. Generate random patients
 3. Enter patients manually
 4. Load deadlock demo scenario
 5. Show patients
 6. Run ONE algorithm (with event log)
 7. Compare ALL algorithms
 8. Toggle Banker's Algorithm ON/OFF
 9. Banker's demo (OFF vs ON on the demo scenario)
 0. Exit
```

## 2.9 Design decisions

- **Tick-based simulation** keeps the logic simple and easy to trace by hand.
- **One ordering key** per algorithm avoids duplicated code and makes the differences easy to explain.
- **`simulate()` takes patients by value**, so every algorithm runs on the same untouched input data.
- **One owner per file** avoids merge conflicts.
- **No threads or mutexes:** shared resources are protected by the Banker's Algorithm inside the simulated time loop.
