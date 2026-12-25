#include "common.h"
using namespace std;

vector<Step> lru(const vector<int>& refs, int n) {

    vector<Step> steps;

    // Initially, all frames are empty
    vector<int> frames(n, -1);

    // Stores the last time each page was used
    vector<int> lastUsed(n, -1);

    for (int t = 0; t < (int)refs.size(); t++) {

        int page = refs[t];

        bool found = false;
        int position = -1;

        // Check whether the page exists
        for (int i = 0; i < n; i++) {

            if (frames[i] == page) {
                found = true;
                position = i;
                break;
            }
        }

        bool fault = !found;

        if (found) {

            // Update the last used time
            lastUsed[position] = t;

        }
        else {

            int replace = -1;

            // Find an empty frame first
            for (int i = 0; i < n; i++) {

                if (frames[i] == -1) {
                    replace = i;
                    break;
                }
            }

            // If no empty frame exists,
            // find the least recently used page
            if (replace == -1) {

                replace = 0;

                for (int i = 1; i < n; i++) {

                    if (lastUsed[i] < lastUsed[replace]) {
                        replace = i;
                    }
                }
            }

            // Insert the requested page
            frames[replace] = page;

            // Update its last used time
            lastUsed[replace] = t;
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
