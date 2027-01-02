# 1. Requirement Engineering

Project: Smart Hospital Operating System Simulator (C++17, standard library only)
Team: Muhammad Sami, Zaheer Jafar, Usman Ahmad

## 1.1 Purpose

Hospitals treat many patients with a limited number of doctors, beds and equipment, and emergency patients
must be served first. An operating system solves the same problem for processes, CPUs and devices. This
project is a console simulator that shows how OS scheduling and resource-allocation algorithms manage
priorities, queues and shared resources in a hospital.

## 1.2 Stakeholders and users

| Stakeholder | Interest |
|---|---|
| Course instructor | Sees correct implementation of OS algorithms and a clear demonstration |
| Students / audience | Learn how FCFS, SJF, Priority, Round Robin and Banker's Algorithm behave |
| Development team | Clear module split, build and test instructions |

## 1.3 Hospital to OS mapping (the model the requirements are based on)

| Hospital | Operating System |
|---|---|
| Patient | Process (PCB = `Patient` struct) |
| Arrival time | Arrival time |
| Treatment duration | CPU burst time |
| Severity (Emergency, Critical, Normal) | Priority (1, 2, 3) |
| Doctor | CPU |
| Waiting room | Ready queue |
| Beds, ventilators, X-ray | Limited resources (Banker's `Available`, `Max`, `Allocation`, `Need`) |
| Emergency interrupts a routine case | Preemption / context switch |

## 1.4 Functional requirements

| ID | Requirement | Priority | Implemented in |
|---|---|---|---|
| FR1 | Model patients as processes with arrival, treatment time, severity and maximum resource needs | Must | `common.h` (`Patient`) |
| FR2 | Configure number of doctors, beds, ventilators, X-ray machines and Round Robin quantum | Must | menu 1, `main.cpp` |
| FR3 | Generate random patients with a chosen emergency percentage and seed | Must | `generator.cpp` |
| FR4 | Enter patients manually with input validation | Should | `generator.cpp` |
| FR5 | FCFS scheduling | Must | `scheduler.cpp` |
| FR6 | SJF (non-preemptive) and SRTF (preemptive) scheduling | Must | `scheduler.cpp` |
| FR7 | Priority scheduling, non-preemptive and preemptive, so an emergency interrupts a less severe case | Must | `scheduler.cpp` |
| FR8 | Round Robin scheduling with a configurable time quantum | Must | `scheduler.cpp` |
| FR9 | Banker's Algorithm: safety algorithm and resource-request algorithm; unsafe requests wait | Must | `banker.cpp` |
| FR10 | Banker's Algorithm can be switched ON/OFF to show deadlock without it | Must | menu 8 and 9 |
| FR11 | Detect deadlock and stop the run with a message | Must | `scheduler.cpp` (step 5) |
| FR12 | Event log of arrivals, grants, preemptions, discharges | Must | `Result::log` |
| FR13 | Text Gantt chart (one row per doctor) | Must | `display.cpp` |
| FR14 | Metrics: average waiting, turnaround, response, emergency response, doctor and bed utilization, throughput, context switches, unsafe requests held back | Must | `display.cpp` |
| FR15 | Compare all six algorithms on the same patient data in one table | Must | `compareAll()` |
| FR16 | Console menu to run all features | Must | `main.cpp` |

## 1.5 Non-functional requirements

| ID | Requirement |
|---|---|
| NFR1 | C++ only, standard library only, no external libraries or other languages |
| NFR2 | Console interface only |
| NFR3 | Repeatable: the same random seed gives identical output |
| NFR4 | Portable: compiles without warnings with g++ `-Wall -Wextra` on C++11, 14, 17 and 20 |
| NFR5 | Robust input: invalid or out-of-range input is rejected and asked again |
| NFR6 | A run of up to 50 patients finishes instantly (tick-based, 1 tick = 1 time unit) |
| NFR7 | Modular code: one owner per file so that team members do not have merge conflicts |

## 1.6 Input limits (from the code)

| Item | Range |
|---|---|
| Doctors | 1 to 8 |
| Beds / ventilators / X-ray machines | 1 to 20 each |
| Round Robin quantum | 1 to 20 |
| Patients | 1 to 50 |
| Arrival time | 0 to 1000 |
| Treatment time | 1 to 100 |
| Severity | 1 = Emergency, 2 = Critical, 3 = Normal |

## 1.7 Use cases

| ID | Use case | Steps |
|---|---|---|
| UC1 | Configure the hospital | Menu 1, enter doctors, resources, quantum |
| UC2 | Generate patients | Menu 2, enter number, emergency %, seed |
| UC3 | Enter patients manually | Menu 3, enter each patient's data |
| UC4 | Run one algorithm | Menu 6, choose algorithm, read log, Gantt chart, statistics |
| UC5 | Compare algorithms | Menu 7, read the comparison table |
| UC6 | Show deadlock avoidance | Menu 9, compare Banker's OFF and ON on the demo scenario |

## 1.8 Assumptions, constraints and out of scope

- Time is discrete; 1 time unit = 1 tick. All data is simulated, there is no real patient data.
- A patient asks for half of its maximum resources on admission and the rest when half of the treatment is done (this makes deadlock possible, so Banker's Algorithm has a purpose).
- Out of scope: real medical decisions, databases, graphical interface, threads, mutexes and semaphores (explicit synchronization is not part of the simulator; resource sharing is handled by the Banker's Algorithm).

## 1.9 Traceability to testing

Every requirement above is checked by at least one test case in `04_Testing.md` (see the traceability table there).
