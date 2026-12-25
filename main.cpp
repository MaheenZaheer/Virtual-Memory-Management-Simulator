#include <iostream>
#include <sstream>
#include <cstdlib>
#include <algorithm>
#include "common.h"
using namespace std;

// Reads a full line; exits if input is closed
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) exit(0);
    return line;
}

// Accepts exactly one number between min and max
int readNumber(const string& prompt, int min, int max) {
    while (true) {
        stringstream ss(readLine(prompt));
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min && value <= max)
            return value;
        cout << "Invalid input. Enter a number from " << min << " to " << max << ".\n";
    }
}

// Accepts both "1 2 3" and "1,2,3"
vector<int> readReferences() {
    while (true) {
        string line = readLine("Page reference string: ");
        replace(line.begin(), line.end(), ',', ' ');
        stringstream ss(line);
        vector<int> refs;
        int page;
        bool valid = true;
        while (ss >> page) {
            if (page < 0) valid = false;
            refs.push_back(page);
        }
        if (!ss.eof()) valid = false;  // found a letter or symbol
        if (valid && !refs.empty() && refs.size() <= 100) return refs;
        cout << "Invalid input. Enter 1 to 100 page numbers (0 or greater).\n";
    }
}

int main() {
    cout << "=== Virtual Memory Management Simulator ===\n";
    vector<int> refs = readReferences();
    int n = readNumber("Number of frames (1-10): ", 1, 10);

    while (true) {
        cout << "\n1. FIFO\n2. LRU\n3. Optimal\n4. Compare all\n"
             << "5. New input\n0. Exit\n";
        int choice = readNumber("Choice: ", 0, 5);
        if (choice == 0) break;
        if (choice == 1) displaySteps("FIFO", fifo(refs, n));
        if (choice == 2) displaySteps("LRU", lru(refs, n));
        if (choice == 3) displaySteps("Optimal", optimal(refs, n));
        if (choice == 4) compareAll(refs, n);
        if (choice == 5) {
            refs = readReferences();
            n = readNumber("Number of frames (1-10): ", 1, 10);
        }
    }
    return 0;
}