// banker.h - Resource Manager + Banker's Algorithm (owner: Zaheer Jafar)
#pragma once
#include <vector>
#include "common.h"

// Safety algorithm: can every ready/running patient still finish, starting from "work"?
bool isSafeState(const std::vector<Patient>& pts, Vec work);

// Resource-request algorithm: try to give "req" to patient p.
// Returns true if granted, false if the patient must wait (not enough resources or unsafe).
bool requestResources(std::vector<Patient>& pts, Patient& p, const Vec& req,
                      Vec& avail, const Config& cfg, Result& r, int t);

// Two-step request: half of Max at admission, the rest when half of the treatment is done.
// Returns false if the patient cannot continue yet.
bool ensureResources(std::vector<Patient>& pts, Patient& p,
                     Vec& avail, const Config& cfg, Result& r, int t);

// Discharge: give all resources of patient p back to Available.
void releaseResources(Patient& p, Vec& avail);
