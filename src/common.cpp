// common.cpp - shared constant tables (owner: group leader)
#include "common.h"

const char* RES_NAME[NR] = {"Beds", "Ventilators", "X-ray"};
const char* ALGO_NAME[NUM_ALGOS] = {
    "FCFS", "SJF (non-preemptive)", "SRTF (preemptive SJF)",
    "Priority (non-preemptive)", "Priority (preemptive)", "Round Robin"};
const char* SEV_NAME[] = {"", "Emergency", "Critical", "Normal"};
