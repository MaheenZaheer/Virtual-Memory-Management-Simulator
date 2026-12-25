#include "common.h"
using namespace std;

vector<Step> fifo(const vector<int>& refs, int n) {

    vector<Step> steps;

    // Initially, all frames are empty
    vector<int> frames(n, -1);

    // Points to the next frame to replace
    int next = 0;

    for (int page : refs) {

        bool found = false;

        // Check whether the page already exists
        for (int i = 0; i < n; i++) {
            if (frames[i] == page) {
                found = true;
                break;
            }
        }

        bool fault = !found;

        // If page is not present, replace a page
        if (fault) {

            frames[next] = page;

            // Move to the next frame
            next = (next + 1) % n;
        }

        // Save the current step
        Step s;
        s.page = page;
        s.frames = frames;
        s.fault = fault;

        steps.push_back(s);
    }

    return steps;
}
