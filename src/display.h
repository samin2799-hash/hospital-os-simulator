// display.h - Statistics and Display (owner: Zaheer Jafar)
#pragma once
#include <vector>
#include "common.h"

// Fill the metrics of Result r after a run (waiting, turnaround, response, utilization, throughput).
// t = final time, busy = total doctor-busy ticks, bedUse = sum of beds held per tick.
void computeStatistics(Result& r, const std::vector<Patient>& pts, const Config& cfg,
                       int t, long busy, long bedUse);

void printPatients(const std::vector<Patient>& pts);
void printGantt(const Result& r);
void printStats(const Result& r, const Config& cfg);
void printLog(const Result& r);
void runOne(const std::vector<Patient>& pts, const Config& cfg, Algo a, bool log);
void compareAll(const std::vector<Patient>& pts, const Config& cfg);
void bankerDemo(Config cfg, const std::vector<Patient>& pts);   // Banker's OFF vs ON
