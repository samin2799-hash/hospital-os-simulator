// banker.cpp - Resource Manager + Banker's Algorithm (owner: Zaheer Jafar)
#include "banker.h"

using namespace std;

// ---- Banker's SAFETY ALGORITHM ---------------------------------------------
// Work = Available. Repeatedly find a patient whose Need (= Max - Allocation) <= Work,
// pretend it finishes and releases its Allocation. Safe if every patient can finish.
bool isSafeState(const vector<Patient>& pts, Vec work) {
    const int n = (int)pts.size();
    vector<bool> fin(n, false);
    int total = 0, cnt = 0;
    for (auto& p : pts) if (p.state == 1 || p.state == 2) total++;
    bool progress = true;
    while (progress) {
        progress = false;
        for (int i = 0; i < n; i++) {
            const Patient& p = pts[i];
            if (!(p.state == 1 || p.state == 2) || fin[i]) continue;
            bool ok = true;
            for (int k = 0; k < NR; k++)
                if (p.maxR[k] - p.alloc[k] > work[k]) ok = false;   // Need <= Work ?
            if (ok) {
                for (int k = 0; k < NR; k++) work[k] += p.alloc[k];
                fin[i] = true; cnt++; progress = true;
            }
        }
    }
    return cnt == total;
}

// ---- RESOURCE-REQUEST ALGORITHM --------------------------------------------
bool requestResources(vector<Patient>& pts, Patient& p, const Vec& req,
                      Vec& avail, const Config& cfg, Result& r, int t) {
    bool zero = true;
    for (int k = 0; k < NR; k++) if (req[k] > 0) zero = false;
    if (zero) return true;
    for (int k = 0; k < NR; k++)
        if (req[k] > avail[k]) return false;                        // not enough physically: wait
    Vec work;
    for (int k = 0; k < NR; k++) { work[k] = avail[k] - req[k]; p.alloc[k] += req[k]; }   // trial allocation
    if (cfg.banker && !isSafeState(pts, work)) {                    // unsafe -> roll back
        for (int k = 0; k < NR; k++) p.alloc[k] -= req[k];
        if (!p.unsafeCounted) {
            p.unsafeCounted = true; r.unsafeHeld++;
            logEvent(r, t, "Banker's: request " + vecToString(req) + " of P" + to_string(p.id) +
                           " is UNSAFE -> held back");
        }
        return false;
    }
    avail = work;
    p.unsafeCounted = false;
    logEvent(r, t, "Granted " + vecToString(req) + " to P" + to_string(p.id) +
                   "  Available now " + vecToString(avail));
    return true;
}

// A patient asks for half of its Max at admission and the rest when half-treated.
bool ensureResources(vector<Patient>& pts, Patient& p,
                     Vec& avail, const Config& cfg, Result& r, int t) {
    if (p.phase == 0) {
        Vec req;
        for (int k = 0; k < NR; k++) req[k] = (p.maxR[k] + 1) / 2;
        if (!requestResources(pts, p, req, avail, cfg, r, t)) return false;
        p.phase = 1;
    }
    if (p.phase == 1 && p.burst - p.remaining >= p.burst / 2) {
        Vec req;
        for (int k = 0; k < NR; k++) req[k] = p.maxR[k] - p.alloc[k];
        if (!requestResources(pts, p, req, avail, cfg, r, t)) return false;
        p.phase = 2;
    }
    return true;
}

// ---- RELEASE at discharge --------------------------------------------------
void releaseResources(Patient& p, Vec& avail) {
    for (int k = 0; k < NR; k++) { avail[k] += p.alloc[k]; p.alloc[k] = 0; }
}
