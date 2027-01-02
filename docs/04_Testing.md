# 4. Testing

## 4.1 Test strategy

| Level | What is tested | How |
|---|---|---|
| Unit / algorithm | Each scheduling algorithm and the Banker's Algorithm | Small patient list, compare the program's Gantt chart and metrics with a hand calculation |
| Integration | Modules together (menu, generator, scheduler, banker, display) | Run every menu option, compare all algorithms on the same data |
| System | Whole program on different workloads and configurations | Emergency-heavy and routine workloads, Banker's ON and OFF |
| Non-functional | Repeatability, input validation, portability, speed | Repeat runs, invalid input, four C++ standards |

Test environment: g++ on Linux, `-Wall -Wextra`, program built from `src/*.cpp`.

## 4.2 Test case 1: hand-calculated scheduling (1 doctor, no resource needs)

Patients: P1 (arrival 0, burst 5), P2 (arrival 1, burst 3), P3 (arrival 2, burst 1), all Normal severity.

| Algorithm | Expected schedule (hand calculation) | Expected waits (P1, P2, P3) | Expected average wait | Program output | Result |
|---|---|---|---|---|---|
| FCFS | P1 0-5, P2 5-8, P3 8-9 | 0, 4, 6 | 3.33 | 3.33 | Pass |
| SJF (non-preemptive) | P1 0-5, P3 5-6, P2 6-9 | 0, 5, 3 | 2.67 | 2.67 | Pass |
| SRTF (preemptive SJF) | P1 0-1, P2 1-2, P3 2-3, P2 3-5, P1 5-9 | 4, 1, 0 | 1.67 | 1.67 | Pass |
| Round Robin, quantum 2 | P1 0-2, P2 2-4, P1 4-6, P3 6-7, P2 7-8, P1 8-9 | 4, 4, 4 | 4.00 | 4.00 | Pass |

Priority scheduling with equal severity behaves like FCFS; the program gives 3.33 for both Priority variants, as expected.

## 4.3 Test case 2: Banker's Algorithm and deadlock (menu 9)

Scenario: 2 doctors, resources (beds, ventilators, X-ray) = (2, 2, 1). P1 and P2 are Normal patients with Max (2, 2, 0); P3 is an Emergency with Max (0, 0, 1).

| Check | Expected | Program output | Result |
|---|---|---|---|
| Banker's OFF | P1 and P2 each hold half of their resources and wait for the rest: deadlock | `DEADLOCK` at t=3, P1 and P2 "NOT TREATED", deadlock = YES | Pass |
| Banker's ON | The unsafe request of P2 is held back, everyone is treated | 1 unsafe request held back, deadlock = no, all 3 patients treated | Pass |
| Preemption | Emergency P3 interrupts a Normal patient | `PREEMPTION: P3 takes doctor 1 from P1` (t=1) | Pass |

## 4.4 Test case 3: comparison on different workloads (menu 7)

Setup: 2 doctors, 4 beds, 2 ventilators, 2 X-ray machines, quantum 2, Banker's ON. Lower waiting time and emergency response are better.

**Default data (8 patients, seed 1, 25% emergencies)**

| Algorithm | AvgWait | EmgResp | Ctx switches |
|---|---|---|---|
| FCFS | 7.75 | 5.00 | 0 |
| SJF | 6.88 | 0.67 | 0 |
| SRTF | 6.88 | 0.67 | 1 |
| Priority (non-preemptive) | 7.38 | 0.67 | 0 |
| Priority (preemptive) | 7.38 | 0.67 | 0 |
| Round Robin | 8.50 | 7.00 | 10 |

**Emergency-heavy (20 patients, 60% emergencies, seed 7)**

| Algorithm | AvgWait | EmgResp | Ctx switches |
|---|---|---|---|
| FCFS | 15.00 | 13.00 | 0 |
| SJF | 10.90 | 5.80 | 0 |
| SRTF | 11.20 | 7.40 | 4 |
| Priority (non-preemptive) | 9.85 | 5.30 | 0 |
| Priority (preemptive) | 10.45 | 4.90 | 5 |
| Round Robin | 18.60 | 17.90 | 24 |

**Routine (20 patients, 5% emergencies, seed 3)**

| Algorithm | AvgWait | Ctx switches |
|---|---|---|
| FCFS | 26.40 | 0 |
| SJF | 23.85 | 0 |
| SRTF | 16.85 | 2 |
| Priority (non-preemptive) | 26.55 | 0 |
| Priority (preemptive) | 26.55 | 1 |
| Round Robin | 31.65 | 36 |

Observations (for these data sets):
- Preemptive Priority gives the best emergency response time on the emergency-heavy workload (4.90, against 13.00 for FCFS).
- SRTF gives the lowest average waiting time on the routine workload (16.85); on the emergency-heavy workload non-preemptive Priority is lowest (9.85).
- Round Robin is fair but has the highest waiting time, the worst emergency response and the most context switches.
- FCFS is the worst for emergencies (the convoy effect).
- The Banker's Algorithm held back unsafe requests in every run (last column of the program's table), and no run deadlocked.

## 4.5 Other test cases

| ID | Test | Expected | Result |
|---|---|---|---|
| T4 | Same random seed twice (15 patients, 30% emergencies, seed 42, compare all) | Identical output | Pass (files identical) |
| T5 | Invalid menu input: `abc`, `99`, `-1` | Each rejected with "Invalid input, try again" | Pass (3 rejections) |
| T6 | Compile with `-Wall -Wextra` using C++11, C++14, C++17, C++20 | No errors, no warnings | Pass |
| T7 | Run time for 50 patients, 6 algorithms compared | Instant | Pass (about 0.004 s) |
| T8 | Modular program against the original single-file program on 13 menu scenarios (all 6 algorithms, Banker's demo, comparison, both workloads, Banker's OFF, new configuration, invalid input) | Byte-identical output | Pass (13 of 13) |

## 4.6 Requirement traceability

| Requirement | Tested by |
|---|---|
| FR1 to FR4 (patients, configuration, generation, manual input) | T3 (default and random data), T4, T5 |
| FR5, FR6, FR8 (FCFS, SJF, SRTF, Round Robin) | Test case 1 |
| FR7 (Priority, preemption) | Test case 2, Test case 3 (emergency-heavy) |
| FR9, FR10, FR11 (Banker's, ON/OFF, deadlock detection) | Test case 2 |
| FR12 to FR14 (log, Gantt chart, metrics) | Test cases 1 to 3 |
| FR15 (comparison table) | Test case 3 |
| FR16 (menu) | T5, T8 |
| NFR3 (repeatable) | T4 |
| NFR4 (portable, warning-free) | T6 |
| NFR5 (input validation) | T5 |
| NFR6 (fast) | T7 |

## 4.7 Known limitations

- Explicit synchronization (threads, mutexes, semaphores) is not implemented. Shared resources are handled by the Banker's Algorithm in the simulated timeline.
- The simulator is tick-based (1 tick = 1 time unit); context-switch time is not modelled.
- The results above depend on the seeds and configuration used; other data can rank the algorithms differently.
