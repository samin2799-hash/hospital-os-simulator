// scheduler.h - Scheduler Module + Queue Manager interface
#pragma once
#include "common.h"

// Runs the whole simulation with the chosen algorithm and returns log, Gantt chart and statistics.
Result simulate(std::vector<Patient> pts, const Config& cfg, Algo algo);
