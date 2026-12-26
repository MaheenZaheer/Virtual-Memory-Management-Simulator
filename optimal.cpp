#include "common.h"
using namespace std;

vector<Step> optimal(const vector<int>& refs, int n) {

    vector<Step> steps;

    // Guard against an invalid frame count
    if (n <= 0) {
        for (int page : refs) {
            Step s;
            s.page = page;
            s.frames = vector<int>();
            s.fault = true;
            steps.push_back(s);
        }
        return steps;
    }

    // Initially, all frames are empty
    vector<int> frames(n, -1);

    for (int t = 0; t < (int)refs.size(); t++) {

        int page = refs[t];

        bool found = false;

        // Check whether the page already exists
        for (int i = 0; i < n; i++) {

            if (frames[i] == page) {
                found = true;
                break;
            }
        }

        bool fault = !found;

        if (fault) {

            int replace = -1;

            // Find an empty frame first
            for (int i = 0; i < n; i++) {

                if (frames[i] == -1) {
                    replace = i;
                    break;
                }
            }

            // If no empty frame exists, replace the page
            // that is used farthest in the future
            if (replace == -1) {

                int farthest = -1;

                for (int i = 0; i < n; i++) {

                    int nextUse = -1;

                    // Look for the next future request of this page
                    for (int j = t + 1; j < (int)refs.size(); j++) {

                        if (refs[j] == frames[i]) {
                            nextUse = j;
                            break;
                        }
                    }

                    // Never used again: replace immediately
                    if (nextUse == -1) {
                        replace = i;
                        break;
                    }

                    // Otherwise keep the page used farthest away
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replace = i;
                    }
                }
            }

            // Insert the requested page
            frames[replace] = page;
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