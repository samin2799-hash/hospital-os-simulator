# Work Division (4 members)

Final code = `final_code_of_os_proj.cpp` split into modules. Output is identical to the single-file version.
Everyone edits ONLY their own files (no merge conflicts).

| # | Member | Files | Part of the OS project |
|---|---|---|---|
| 1 | Muhammad Sami | `src/scheduler.cpp`, `src/scheduler.h` | CPU scheduling |
| 2 | Zaheer Jafar | `src/banker.cpp`, `src/banker.h` | Resource allocation + Banker's Algorithm |
| 3 | Usman Ahmad | `src/generator.cpp`, `src/generator.h`, `src/main.cpp` | Patient generator, queue input, console menu |
| 4 | [4th member] | `src/display.cpp`, `src/display.h` | Statistics, Gantt chart, comparison, testing, report/slides |
| all | everybody | `src/common.h`, `src/common.cpp` | Shared structs (Patient, Config, Result) - read by all |

## What each member must be able to explain (viva)

### 1. Muhammad Sami - Scheduler (`simulate()` in scheduler.cpp)
- The 6 steps of one time tick: admission, resource check, preemption, dispatch, deadlock check, execute.
- `key()`: how FCFS / SJF / SRTF / Priority / RR differ only by the ordering key.
- Preemption (step 3): worst running patient vs best waiting patient.
- Round Robin quantum handling, context-switch counting.
- Theory: convoy effect, why SJF gives minimum average waiting time, starvation and aging.

### 2. Zaheer Jafar - Banker's Algorithm (banker.cpp)
- `isSafeState()` = safety algorithm (Work, Need <= Work, safe sequence).
- `requestResources()` = request algorithm (check Available, trial allocation, rollback if unsafe).
- `ensureResources()` = two-step request (half of Max at start, rest at half treatment) and why that makes deadlock possible.
- `releaseResources()` at discharge.
- Theory: 4 deadlock conditions, safe vs unsafe state, Need = Max - Allocation.

### 3. Usman Ahmad - Generator + Menu (generator.cpp, main.cpp)
- `generateRandom()`: severity probabilities, burst by severity, random Max resources, seed for repeatable tests.
- `loadDemo()`: why this scenario deadlocks without Banker's and works with it.
- `readInt()` input validation and the menu loop in `main()`.
- Be ready to run live: option 9 (Banker's demo), 2 then 7 (emergency-heavy vs routine comparison).

### 4. [4th member] - Statistics + Display (display.cpp)
- `computeStatistics()`: waiting = finish - arrival - burst, turnaround = finish - arrival, response = start - arrival, doctor/bed utilization, throughput.
- `printGantt()`, `printStats()`, `compareAll()` and how to read the comparison table.
- Owns the final report and slides: fill in the empty names/IDs, check numbers against the program output.

## Suggested order of work
1. Everyone: compile and run the program, read `README.md` and `TEAM_GUIDE.md`.
2. Each member: read own files + `common.h`, write 5 own notes/questions (see Viva_Guide.md).
3. Each member: make a small change in own file (for example add a comment, or Zaheer adds a print), commit on own branch, open a Pull Request. This proves who understands what.
4. Leader merges, everyone pulls, final run of all menu options.
