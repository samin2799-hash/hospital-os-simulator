// common.h - shared types used by every module (owner: group leader)
#pragma once
#include <array>
#include <string>
#include <vector>

constexpr int NR = 3;                       // number of resource types
using Vec = std::array<int, NR>;
extern const char* RES_NAME[NR];            // "Beds", "Ventilators", "X-ray"

enum Algo { FCFS, SJF, SRTF, PRIO_NP, PRIO_P, RR, NUM_ALGOS };
extern const char* ALGO_NAME[NUM_ALGOS];
extern const char* SEV_NAME[];              // index 1..3 = Emergency, Critical, Normal

struct Patient {                            // = PCB (process control block)
    int id = 0, arrival = 0, burst = 1, sev = 3;   // sev: 1=Emergency 2=Critical 3=Normal
    Vec maxR{};                             // Banker's "Max" row
    // runtime state
    Vec alloc{};                            // Banker's "Allocation" row
    int remaining = 0, start = -1, finish = -1;
    int phase = 0;                          // 0 nothing held, 1 first half requested, 2 everything requested
    int state = 0;                          // 0 not arrived, 1 ready, 2 running, 4 done
    int qUsed = 0;                          // Round Robin quantum counter
    bool unsafeCounted = false;
};

struct Config {
    int doctors = 2;
    Vec total{4, 2, 2};                     // beds, ventilators, x-ray machines
    int quantum = 2;
    bool banker = true;
};

struct Result {
    std::vector<Patient> pts;
    std::vector<std::vector<int>> gantt;    // gantt[doctor][time] = patient id or -1
    std::vector<std::string> log;
    int makespan = 0, ctx = 0, unsafeHeld = 0;
    bool deadlock = false;
    double avgWait = 0, avgTat = 0, avgResp = 0, emgResp = 0, docUtil = 0, bedUtil = 0, thr = 0;
};

inline std::string vecToString(const Vec& v) {
    return "(" + std::to_string(v[0]) + "," + std::to_string(v[1]) + "," + std::to_string(v[2]) + ")";
}
inline void logEvent(Result& r, int t, const std::string& s) {
    r.log.push_back("[t=" + std::to_string(t) + "] " + s);
}
