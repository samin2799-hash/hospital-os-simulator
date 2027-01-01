# Software Engineering Model and Process

Project: Smart Hospital Operating System Simulator (C++17)
Team: Muhammad Sami, Zaheer Jafar, Usman Ahmad, [4th member]

> NOTE FOR THE GROUP: use the model your instructor taught in class (Waterfall / Incremental / Agile-Scrum).
> This document uses the **Incremental model with short Agile-style iterations**, which matches how the code is
> organised. Fill in the real dates and check the boxes only for work you really did.

## 1. Chosen model: Incremental (iterative) development

The simulator was built as a working core first, and every increment adds one more feature on top of
a program that already runs. Each increment is coded, tested, and committed to GitHub before the next one starts.

Why this model fits: the requirements are clear from the proposal, the features are independent modules,
and a working program after every increment lets us demonstrate and test early.

## 2. Phases of the process

| Phase | What we did | Output |
|---|---|---|
| Requirements | Read the lab announcement, wrote the proposal (objectives, scope, metrics) | Project proposal |
| Design | Mapped hospital concepts to OS concepts, split into 6 modules | Module diagram (report Figure 1) |
| Implementation | Built the program in increments (section 3) | C++ source in `src/` |
| Testing | Ran every algorithm on the same data, tested Banker's ON/OFF, many random seeds | Results tables and graphs in the report |
| Deployment / delivery | GitHub repository, README, build instructions | Repository |
| Documentation | Final report, slides, viva guide | `docs/` and report |

## 3. Increments

| Increment | Content | Module / owner | Done | Date |
|---|---|---|---|---|
| 1 | Data structures (Patient, Config, Result), patient generator, basic simulation loop with FCFS | common, generator / Usman | [ ] | ____ |
| 2 | Remaining schedulers: SJF, SRTF, Priority (NP and preemptive), Round Robin | scheduler / Sami | [ ] | ____ |
| 3 | Resource manager and Banker's Algorithm (safety + request) | banker / Zaheer | [ ] | ____ |
| 4 | Statistics, Gantt chart, comparison table | display / [4th member] | [ ] | ____ |
| 5 | Menu, demo scenario, integration testing | main, generator / Usman | [ ] | ____ |
| 6 | Experiments, final report, slides | all | [ ] | ____ |

## 4. Team roles and version control process

- Every member owns their own files (see `WORK_DIVISION.md`), so merge conflicts are avoided.
- Each member works on their own Git branch (`name-part`), commits often with a clear message, and opens a Pull Request.
- The group leader reviews the Pull Request and merges into `main`.
- After every merge all members pull `main` and check that the program still builds and runs.

## 5. Testing strategy

| Test | How | Expected result |
|---|---|---|
| Algorithm correctness | Small manual patient list, compare Gantt chart with hand calculation | Same schedule |
| Deadlock scenario | Menu 9 (demo scenario) with Banker's OFF then ON | OFF: deadlock, ON: all patients treated |
| Same data for all algorithms | Menu 7 | Comparison table, no crash |
| Different workloads | Menu 2 with 60% and 5% emergencies | Priority best for emergency response |
| Repeatability | Same random seed twice | Identical output |

## 6. Risks and how we handled them

| Risk | Handling |
|---|---|
| Scope too large | Only standard library, console interface, no real data |
| Merge conflicts | One owner per file |
| Deadlock in the simulator itself | Banker's Algorithm, plus deadlock detection that stops the run |
| Different compilers | Tested with C++11 to C++20 flags |
