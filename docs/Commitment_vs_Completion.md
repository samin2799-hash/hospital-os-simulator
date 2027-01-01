# Project Completion Against Commitment

Every commitment in the approved proposal, and where it is in the project.

| # | Commitment in the proposal | Status | Where / evidence |
|---|---|---|---|
| 1 | Model patients as processes, doctors/beds/equipment as resources | Done | `Patient` struct, `Config`, report section 3 |
| 2 | FCFS, SJF, Priority, Round Robin | Done | `scheduler.cpp`, menu 6 and 7 |
| 3 | Both non-preemptive SJF and preemptive SRTF | Done | algorithms "SJF" and "SRTF" |
| 4 | Preemptive priority: emergency interrupts a less severe case | Done | "Priority (preemptive)", log shows PREEMPTION lines |
| 5 | Banker's Algorithm: safety and resource-request algorithm | Done | `banker.cpp` (`isSafeState`, `requestResources`) |
| 6 | Unsafe requests wait | Done | "held back" lines in the log, counted in statistics |
| 7 | Compare all algorithms on the same patient data | Done | menu 7 |
| 8 | C++ only, standard library only, console interface | Done | whole project |
| 9 | Log, text Gantt chart, statistics for each algorithm | Done | `display.cpp` |
| 10 | Configurable number of doctors, beds, equipment | Done | menu 1 |
| 11 | Patient arrival, queuing, treatment, discharge | Done | event log |
| 12 | Metrics: waiting, turnaround, emergency response, doctor and bed utilization, throughput, unsafe requests | Done | summary and comparison table |
| 13 | Comparison: best algorithm for emergency-heavy vs routine workloads | Done | report section 8 and 9 |
| 14 | Final report with results, graphs and analysis | Done | `Hospital_OS_Simulator_Final_Report.docx` |
| 15 | Git and GitHub version control | In progress: complete when every member has pushed their own commits | repository |
| 16 | Diagrams with draw.io | Partly: the module diagram was made with another tool | report Figure 1 (redo in draw.io if required) |
| 17 | "Synchronization" (mentioned in problem statement and expected outcomes) | NOT implemented as separate mutex/semaphore code | see note below |

## Note on item 17 (synchronization)

The proposal mentions synchronization, but the current program handles shared resources through resource
allocation (Banker's Algorithm) and does not use explicit semaphores, mutexes or threads. Choose one:

1. Ask the instructor whether resource allocation with Banker's counts as the synchronization part.
2. Add a small synchronization demo (for example a counting semaphore for beds shared by doctor threads).
   This needs extra work and every member must be able to explain it.
3. Mention it honestly in the report under limitations.

Do not claim synchronization in the viva unless it is really in the code.
