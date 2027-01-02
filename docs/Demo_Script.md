# Demo Script (about 5 minutes)

Before the demo: compile once, open the terminal in the project folder, run `./hospital`.

| Step | Who | Menu | What to say |
|---|---|---|---|
| 1 | Usman | Show the menu, option 5 | "Patients are processes: arrival, treatment time, severity, maximum resources." |
| 2 | Sami | 6, choose 1 (FCFS), then 5 (Priority preemptive) | "In FCFS an emergency waits behind long cases. In preemptive priority it takes a doctor at once (point at the PREEMPTION line in the log and the Gantt chart)." |
| 3 | Zaheer | 9 (Banker's demo) ,|2 (5 emergency %), then 7"With Banker's OFF both patients hold half of their resources and wait: deadlock. With Banker's ON the unsafe request is held back and everyone is treated." ,"Routine workload. Read the table: waiting time, emergency response, utilization."|
| 4 | Usman | 2 (60 emergency %), then 7 | "Emergency-heavy workload: compare all six algorithms." |
| 6 | All | Conclusion | "SRTF has the lowest waiting time, Priority is best for emergencies, Round Robin is fair but slow, Banker's prevents deadlock." |

