#include "common.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

void displaySteps(const string& name,
                  const vector<Step>& steps) {
    cout << "\n========================================================\n";
    cout << "             " << name << " PAGE REPLACEMENT\n";
    cout << "========================================================\n";

    if (steps.empty()) {
        cout << "\nNo simulation steps available.\n";
        cout << "\n--------------------------------------------------------\n";
        cout << "SIMULATION SUMMARY\n";
        cout << "--------------------------------------------------------\n";
        cout << "Total Requests:       0\n";
        cout << "Total Page Faults:    0\n";
        cout << "Total Page Hits:      0\n";
        cout << "Page Fault Rate:      0.00%\n";
        cout << "Page Hit Rate:        0.00%\n";
        cout << "========================================================\n";
        return;
    }

    const size_t frameCount = steps.front().frames.size();
    for (size_t i = 0; i < steps.size(); ++i) {
        if (steps[i].frames.size() != frameCount) {
            cout << "\nINVALID DISPLAY DATA: step " << (i + 1)
                 << " has " << steps[i].frames.size()
                 << " frame entries; expected " << frameCount << ".\n";
            cout << "========================================================\n";
            return;
        }
    }

    cout << "\n";
    cout << left << setw(8) << "Step"
         << setw(8) << "Page";
    for (size_t i = 0; i < frameCount; ++i) {
        ostringstream frameTitle;
        frameTitle << "Frame " << (i + 1);
        cout << setw(12) << frameTitle.str();
    }
    cout << "Status\n";
    cout << "--------------------------------------------------------\n";

    int faults = 0;
    for (size_t i = 0; i < steps.size(); ++i) {
        cout << left << setw(8) << (i + 1)
             << setw(8) << steps[i].page;
        for (size_t j = 0; j < frameCount; ++j) {
            cout << setw(12) << steps[i].frames[j];
        }
        cout << (steps[i].fault ? "FAULT" : "HIT") << "\n";
        if (steps[i].fault) {
            ++faults;
        }
    }

    const int requests = static_cast<int>(steps.size());
    const int hits = requests - faults;
    const double faultRate = requests == 0
        ? 0.0
        : (static_cast<double>(faults) * 100.0) / requests;
    const double hitRate = requests == 0
        ? 0.0
        : (static_cast<double>(hits) * 100.0) / requests;

    cout << "\n--------------------------------------------------------\n";
    cout << "SIMULATION SUMMARY\n";
    cout << "--------------------------------------------------------\n";
    cout << "Total Requests:       " << requests << "\n";
    cout << "Total Page Faults:    " << faults << "\n";
    cout << "Total Page Hits:      " << hits << "\n";
    cout << fixed << setprecision(2);
    cout << "Page Fault Rate:      " << faultRate << "%\n";
    cout << "Page Hit Rate:        " << hitRate << "%\n";
    cout << "========================================================\n";
}
