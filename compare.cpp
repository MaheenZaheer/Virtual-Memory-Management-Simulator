#include "common.h"
#include <iostream>
using namespace std;

// Counts page faults in a list of steps
static int countFaults(const vector<Step>& steps) {
    int faults = 0;
    for (const Step& s : steps) {
        if (s.fault) faults++;
    }
    return faults;
}

void compareAll(const vector<int>& refs, int n) {

    vector<Step> fifoSteps = fifo(refs, n);
    vector<Step> lruSteps = lru(refs, n);
    vector<Step> optimalSteps = optimal(refs, n);

    int total = (int)refs.size();
    int fifoFaults = countFaults(fifoSteps);
    int lruFaults = countFaults(lruSteps);
    int optimalFaults = countFaults(optimalSteps);

    cout << "\n=== Comparison (frames = " << n
         << ", references = " << total << ") ===\n";
    cout << "Algorithm   Faults   Hits\n";
    cout << "FIFO        " << fifoFaults << "   "
         << (total - fifoFaults) << "\n";
    cout << "LRU         " << lruFaults << "   "
         << (total - lruFaults) << "\n";
    cout << "Optimal     " << optimalFaults << "   "
         << (total - optimalFaults) << "\n";
}