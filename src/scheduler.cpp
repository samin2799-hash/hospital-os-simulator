// scheduler.cpp - Scheduler Module (FCFS, SJF, SRTF, Priority NP/P, Round Robin) + Queue Manager
#include "scheduler.h"
#include "banker.h"
#include "display.h"
#include <algorithm>
using namespace std;

Result simulate(vector<Patient> pts, const Config& cfg, Algo algo) {
    Result r;
    const int n = (int)pts.size();
    for (auto& p : pts) {
        p.remaining = p.burst; p.start = p.finish = -1; p.phase = 0;
        p.state = 0; p.qUsed = 0; p.alloc = {}; p.unsafeCounted = false;
    }
    Vec avail = cfg.total;
    vector<int> doc(cfg.doctors, -1);       // doctor -> patient index
    vector<int> ready;                      // the ready queue (patient indices)
    r.gantt.assign(cfg.doctors, {});
    int t = 0, done = 0;
    long busy = 0, bedUse = 0;
    const bool preemptive = (algo == SRTF || algo == PRIO_P);

    auto logf = [&](const string& s) { logEvent(r, t, s); };
    auto ensure = [&](Patient& p) { return ensureResources(pts, p, avail, cfg.banker, t, r); };

    // ordering key of the algorithm: smaller key = served first
    auto key = [&](int i) -> array<int, 3> {
        const Patient& p = pts[i];
        switch (algo) {
            case SJF:  return {p.burst, p.arrival, p.id};
            case SRTF: return {p.remaining, p.arrival, p.id};
            case PRIO_NP: case PRIO_P: return {p.sev, p.arrival, p.id};
            default:   return {p.arrival, p.id, 0};
        }
    };
    auto sortedReady = [&]() {
        vector<int> v = ready;
        if (algo != RR) stable_sort(v.begin(), v.end(), [&](int a, int b) { return key(a) < key(b); });
        return v;                           // Round Robin keeps pure FIFO order
    };
    auto removeReady = [&](int idx) { ready.erase(find(ready.begin(), ready.end(), idx)); };

    while (done < n && t < 100000) {
        // 1. admission (long-term scheduler)
        for (int i = 0; i < n; i++)
            if (pts[i].state == 0 && pts[i].arrival <= t) {
                pts[i].state = 1; ready.push_back(i);
                logf("P" + to_string(pts[i].id) + " arrives (" + SEV_NAME[pts[i].sev] + ", burst " + to_string(pts[i].burst) + ")");
            }

        // 2. running patients whose 2nd-phase request cannot be granted give up the doctor
        for (int d = 0; d < cfg.doctors; d++)
            if (doc[d] >= 0 && !ensure(pts[doc[d]])) {
                logf("P" + to_string(pts[doc[d]].id) + " must wait for resources, doctor " + to_string(d + 1) + " freed");
                pts[doc[d]].state = 1; ready.push_back(doc[d]); doc[d] = -1;
            }

        // 3. preemption (emergency interrupt / shorter remaining time)
        if (preemptive) {
            bool changed = true;
            while (changed) {
                changed = false;
                int worstD = -1;
                for (int d = 0; d < cfg.doctors; d++)
                    if (doc[d] >= 0 && (worstD < 0 || key(doc[worstD]) < key(doc[d]))) worstD = d;
                if (worstD < 0) break;
                for (int c : sortedReady()) {
                    if (!(key(c) < key(doc[worstD]))) break;
                    if (ensure(pts[c])) {
                        int victim = doc[worstD];
                        logf("PREEMPTION: P" + to_string(pts[c].id) + " takes doctor " + to_string(worstD + 1) +
                             " from P" + to_string(pts[victim].id));
                        pts[victim].state = 1; ready.push_back(victim);
                        removeReady(c); pts[c].state = 2; pts[c].qUsed = 0; doc[worstD] = c;
                        if (pts[c].start < 0) pts[c].start = t;
                        r.ctx++; changed = true; break;
                    }
                }
            }
        }

        // 4. dispatch to idle doctors (short-term scheduler)
        for (int d = 0; d < cfg.doctors; d++) {
            if (doc[d] >= 0) continue;
            for (int c : sortedReady()) {
                if (!ensure(pts[c])) continue;              // skipped: resources unavailable / unsafe
                removeReady(c); pts[c].state = 2; pts[c].qUsed = 0; doc[d] = c;
                if (pts[c].start < 0) pts[c].start = t;
                logf("Doctor " + to_string(d + 1) + " starts P" + to_string(pts[c].id));
                break;
            }
        }

        // 5. deadlock detection
        bool anyRunning = false; int pending = 0;
        for (int d = 0; d < cfg.doctors; d++) if (doc[d] >= 0) anyRunning = true;
        for (auto& p : pts) if (p.state == 0) pending++;
        if (!anyRunning && !ready.empty() && pending == 0) {
            r.deadlock = true;
            logf("*** DEADLOCK: every waiting patient needs resources held by another waiting patient ***");
            break;
        }

        // 6. execute one time unit
        for (int i = 0; i < n; i++) bedUse += (pts[i].state == 1 || pts[i].state == 2) ? pts[i].alloc[0] : 0;
        for (int d = 0; d < cfg.doctors; d++) {
            if (doc[d] < 0) { r.gantt[d].push_back(-1); continue; }
            Patient& p = pts[doc[d]];
            r.gantt[d].push_back(p.id);
            p.remaining--; p.qUsed++; busy++;
            if (p.remaining == 0) {
                p.finish = t + 1; p.state = 4; done++;
                releaseResources(p, avail);
                logf("P" + to_string(p.id) + " discharged, resources released. Available " + vecToString(avail));
                doc[d] = -1;
            } else if (algo == RR && p.qUsed >= cfg.quantum) {
                p.state = 1; ready.push_back(doc[d]); r.ctx++;
                logf("Quantum over: P" + to_string(p.id) + " back to waiting room");
                doc[d] = -1;
            }
        }
        t++;
    }

    r.makespan = t; r.pts = pts;
    computeStatistics(r, cfg, busy, bedUse);   // Statistics module
    return r;
}
