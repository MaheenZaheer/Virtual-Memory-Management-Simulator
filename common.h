
#pragma once

#include <string>
#include <vector>

struct Step {
    int page;                 // Requested page
    std::vector<int> frames;  // Frames after request (-1 = empty)
    bool fault;               // True if page fault occurred
};

// Member 2: FIFO and LRU
std::vector<Step> fifo(const std::vector<int>& refs, int n);
std::vector<Step> lru(const std::vector<int>& refs, int n);

// Member 3: Optimal
std::vector<Step> optimal(const std::vector<int>& refs, int n);

// Member 4: Display
void displaySteps(const std::string& name,
                  const std::vector<Step>& steps);

// Member 3: Comparison
void compareAll(const std::vector<int>& refs, int n);
