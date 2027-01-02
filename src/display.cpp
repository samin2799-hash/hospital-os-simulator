// display.cpp - Statistics and Display (owner: Zaheer Jafar)
#include "display.h"
#include "scheduler.h"          // simulate()
#include <algorithm>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// ---------------------------------------------------------------------------
//  Statistics
//    waiting = finish - arrival - burst     turnaround = finish - arrival
//    response = start - arrival             emergency response = response of severity-1 patients
// ---------------------------------------------------------------------------
void computeStatistics(Result& r, const vector<Patient>& pts, const Config& cfg,
                       int t, long busy, long bedUse) {
    r.makespan = t; r.pts = pts;
    int fin = 0, emg = 0;
    for (auto& p : pts) {
        if (p.state != 4) continue;
        fin++;
        r.avgTat += p.finish - p.arrival;
        r.avgWait += p.finish - p.arrival - p.burst;
        r.avgResp += p.start - p.arrival;
        if (p.sev == 1) { r.emgResp += p.start - p.arrival; emg++; }
    }
    if (fin) { r.avgTat /= fin; r.avgWait /= fin; r.avgResp /= fin; }
    if (emg) r.emgResp /= emg;
    if (t > 0) {
        r.docUtil = 100.0 * busy / ((double)cfg.doctors * t);
        r.bedUtil = 100.0 * bedUse / ((double)cfg.total[0] * t);
        r.thr = (double)fin / t;
    }
}

// ---------------------------------------------------------------------------
//  Printing
// ---------------------------------------------------------------------------
void printPatients(const vector<Patient>& pts) {
    cout << "\n ID  Arrival  Burst  Severity    Max(Bed,Vent,Xray)\n";
    cout << " ------------------------------------------------\n";
    for (auto& p : pts)
        printf(" %-3d %-8d %-6d %-11s (%d,%d,%d)\n", p.id, p.arrival, p.burst, SEV_NAME[p.sev],
               p.maxR[0], p.maxR[1], p.maxR[2]);
}

void printGantt(const Result& r) {
    cout << "\n--- Gantt chart (rows = doctors, '.' = idle) ---\n";
    const int W = 20;
    for (int from = 0; from < r.makespan; from += W) {
        int to = min(r.makespan, from + W);
        cout << "Time  ";
        for (int t = from; t < to; t++) printf("%-4d", t);
        cout << "\n";
        for (size_t d = 0; d < r.gantt.size(); d++) {
            printf("Dr%-3d", (int)d + 1);
            for (int t = from; t < to; t++) {
                string cell = r.gantt[d][t] < 0 ? "." : "P" + to_string(r.gantt[d][t]);
                printf("%-4s", cell.c_str());
            }
            cout << "\n";
        }
        cout << "\n";
    }
}

void printStats(const Result& r, const Config& cfg) {
    cout << "\n--- Per-patient results ---\n";
    cout << " ID  Severity    Start  Finish  Wait  Turnaround  Response\n";
    for (auto& p : r.pts) {
        if (p.state != 4) { printf(" %-3d %-11s NOT TREATED (deadlock / starved)\n", p.id, SEV_NAME[p.sev]); continue; }
        printf(" %-3d %-11s %-6d %-7d %-5d %-11d %-d\n", p.id, SEV_NAME[p.sev], p.start, p.finish,
               p.finish - p.arrival - p.burst, p.finish - p.arrival, p.start - p.arrival);
    }
    cout << fixed << setprecision(2);
    cout << "\n--- Summary ---\n";
    cout << "Average waiting time      : " << r.avgWait << "\n";
    cout << "Average turnaround time   : " << r.avgTat << "\n";
    cout << "Average response time     : " << r.avgResp << "\n";
    cout << "Emergency response time   : " << r.emgResp << "\n";
    cout << "Doctor (CPU) utilization  : " << r.docUtil << " %\n";
    cout << "Bed utilization           : " << r.bedUtil << " %\n";
    cout << "Throughput                : " << r.thr << " patients/time unit\n";
    cout << "Context switches/preempts : " << r.ctx << "\n";
    cout << "Unsafe requests held back : " << r.unsafeHeld << "  (Banker's " << (cfg.banker ? "ON" : "OFF") << ")\n";
    cout << "Deadlock occurred         : " << (r.deadlock ? "YES" : "no") << "\n";
}

void printLog(const Result& r) {
    cout << "\n--- Event log ---\n";
    for (auto& s : r.log) cout << s << "\n";
}

void runOne(const vector<Patient>& pts, const Config& cfg, Algo a, bool log) {
    Result r = simulate(pts, cfg, a);
    cout << "\n==================== " << ALGO_NAME[a] << " ====================\n";
    if (log) printLog(r);
    printGantt(r);
    printStats(r, cfg);
}

void compareAll(const vector<Patient>& pts, const Config& cfg) {
    cout << "\n=== Comparison on the same patient data (Doctors=" << cfg.doctors << ", Beds=" << cfg.total[0]
         << ", Vent=" << cfg.total[1] << ", Xray=" << cfg.total[2] << ", Quantum=" << cfg.quantum
         << ", Banker's " << (cfg.banker ? "ON" : "OFF") << ") ===\n";
    printf("%-27s %7s %7s %7s %8s %7s %7s %6s %5s %6s\n", "Algorithm", "AvgWait", "AvgTAT", "AvgResp",
           "EmgResp", "Doc%", "Bed%", "Thru", "CtxSw", "Unsafe");
    for (int a = 0; a < NUM_ALGOS; a++) {
        Result r = simulate(pts, cfg, (Algo)a);
        printf("%-27s %7.2f %7.2f %7.2f %8.2f %7.1f %7.1f %6.2f %5d %6d%s\n", ALGO_NAME[a], r.avgWait, r.avgTat,
               r.avgResp, r.emgResp, r.docUtil, r.bedUtil, r.thr, r.ctx, r.unsafeHeld, r.deadlock ? "  DEADLOCK" : "");
    }
}

void bankerDemo(Config cfg, const vector<Patient>& pts) {
    cout << "\n######## Demo: same patients, Banker's OFF vs ON (Priority preemptive) ########";
    cfg.banker = false; runOne(pts, cfg, PRIO_P, true);
    cfg.banker = true;  runOne(pts, cfg, PRIO_P, true);
}
