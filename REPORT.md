# Virtual Memory Management Simulator

## 1. Project Title

Virtual Memory Management Simulator

## 2. Introduction

This project is a C++11 command-line simulator for three virtual-memory page replacement algorithms: FIFO, LRU, and Optimal. The application accepts a page-reference string and frame count, executes the selected algorithm, and records the state of memory after every request.

The Member 4 contribution provides a shared step-by-step display function and this project report. It integrates with the existing `Step` structure and all three algorithm implementations without changing the algorithms or menu behavior.

## 3. Problem Statement

Operating systems commonly replace resident pages when a new page is referenced and no free memory frame is available. The replacement decision differs between algorithms. This project demonstrates those differences by:

- Processing a sequence of integer page references.
- Tracking memory-frame contents.
- Counting page faults and page hits.
- Comparing FIFO, LRU, and Optimal behavior.
- Presenting each request and resulting frame state clearly.

## 4. Project Objectives

- Implement a readable page-replacement simulation display.
- Support dynamic frame counts rather than hardcoding a fixed table width.
- Count requests, faults, and hits from recorded `Step` objects.
- Safely handle empty and invalid display input.
- Preserve the existing console menu and input format.
- Integrate Member 4 code with the existing FIFO, LRU, Optimal, and comparison implementations.
- Compile the complete application under C++11 and validate representative cases.
- Document the implementation and actual test results accurately.

## 5. Overview of Virtual Memory Management

Virtual memory separates a program's logical address space from the physical memory available to it. A page is a fixed-size logical memory unit, while a frame is a fixed-size physical memory location. When a referenced page is not resident in memory, a page fault occurs and the operating system loads the page, replacing a resident page if all frames are occupied.

The simulator represents an empty frame by `-1`. It does not model disk access, address translation, or page-table data structures; it focuses on page-replacement decisions and frame-state output.

## 6. Page Replacement Concepts

A **page fault** occurs when the requested page is absent from memory. A **page hit** occurs when the page is already resident. The relevant statistics are:

- Fault count = number of steps whose `fault` field is true.
- Hit count = total requests minus fault count.
- Fault rate = faults divided by requests, expressed as a percentage.
- Hit rate = hits divided by requests, expressed as a percentage.

No division is performed when the request count is zero.

## 7. FIFO Algorithm

FIFO (First-In, First-Out) replaces the resident page that was loaded earliest. Its implementation maintains a next-frame index and moves sequentially through the frames. FIFO does not consider how recently or how soon a page is needed.

## 8. LRU Algorithm

LRU (Least Recently Used) replaces the resident page that has not been used for the longest time. The implementation stores the last-used time for each frame and chooses the smallest value when replacement is required.

## 9. Optimal Algorithm

The Optimal algorithm replaces the resident page whose next future use occurs farthest in the future. A page that is never used again is selected first. It provides the theoretical best offline replacement result because it uses the complete future reference string.

## 10. System Architecture

The application uses `common.h` as the shared interface:

- `Step` stores the requested page, frame contents after processing, and the fault result.
- `fifo.cpp`, `lru.cpp`, and `optimal.cpp` generate vectors of `Step` objects.
- `display.cpp` renders a sequence of steps and its summary.
- `compareAll()` requests all three result sets and prints fault and hit totals.
- `main.cpp` provides input validation and menu control.

`stubs.cpp` is included in the build command but contains no implementation definitions after stale placeholder removal.

## 11. Software and Tools Used

- C++11
- GCC/G++ with `-std=c++11 -Wall`
- Git and GitHub
- Windows PowerShell for build and test execution

## 12. Project File Structure

- `common.h`: shared `Step` type and function declarations.
- `main.cpp`: input handling and menu.
- `fifo.cpp`: FIFO implementation.
- `lru.cpp`: LRU implementation.
- `optimal.cpp`: Optimal implementation.
- `compare.cpp`: side-by-side comparison implementation.
- `display.cpp`: Member 4 step table and summary display.
- `stubs.cpp`: placeholder-file integration remnant with no duplicate implementations.
- `REPORT.md`: project documentation.
- `.gitignore`: excludes generated executables and IDE/build artifacts.

## 13. Implementation Details

`displaySteps(name, steps)` performs the following work:

1. Prints a centered algorithm heading.
2. Detects an empty step vector and prints a zero-request summary.
3. Uses the first step's frame count to build the table header dynamically.
4. Verifies that every step has exactly the same frame-vector size.
5. Reports inconsistent frame data and stops before displaying or calculating misleading statistics.
6. Prints each page, all frame contents, and `FAULT` or `HIT`.
7. Counts the fault and hit totals from the actual `fault` fields.
8. Prints fixed-point percentages with two decimal places.

The display does not modify `Step` objects or simulation results.

## 14. Step-by-Step Simulation Explanation

For each page request, an algorithm checks whether the page exists in one of the frames. A hit leaves the resident frame contents unchanged, except for LRU timestamp updates internal to its implementation. A fault either inserts the page into an empty frame or replaces a frame according to the selected algorithm. The resulting frame vector is copied into a `Step` before the next reference is processed.

## 15. Page Faults and Page Hits

Every request creates one `Step`. For a valid sequence, the frame vector has exactly the algorithm frame count. A fault or hit is represented solely by the `Step::fault` Boolean. Empty frames remain `-1`. Display output is derived only from these stored values.

## 16. Algorithm Comparison

For the team reference string and three frames, the implemented algorithms produce:

| Algorithm | Page Faults | Page Hits |
|---|---:|---:|
| FIFO | 10 | 3 |
| LRU | 9 | 4 |
| Optimal | 7 | 6 |

This comparison demonstrates that knowing future requests allows Optimal to outperform FIFO and LRU for this sequence.

## 17. Testing and Validation

The project was compiled with:

```text
g++ -std=c++11 -Wall main.cpp fifo.cpp lru.cpp optimal.cpp compare.cpp display.cpp stubs.cpp -o sim
```

The build completed successfully with no compiler warnings or errors. An assertion harness was also compiled and passed tests for step count, frame count, expected faults, repeated pages, dynamic frame output, empty display data, invalid frame vectors, all-fault sequences, and all-hit sequences.

### Actual Test Results

| Test | Actual result |
|---|---|
| Team sequence, 3 frames | FIFO 10 faults/3 hits; LRU 9 faults/4 hits; Optimal 7 faults/6 hits |
| Single frame, `1 2 1 3 1` | LRU and the comparison produced 5 faults/0 hits |
| Repeated pages, `1 1 1 1 1`, 3 frames | 1 fault/4 hits |
| More frames, `1 2 3 1 2 3`, 5 frames | 3 faults/3 hits and unused frames remained `-1` |
| All unique pages, `1 2 3 4 5`, 3 frames | 5 faults/0 hits |
| Empty display vector | Safely printed zero totals and 0.00% rates |
| Inconsistent frame vectors | Clearly reported an invalid data-size mismatch |
| Valid no-hit sequence | Displayed 5 faults and 0 hits, with 100.00% fault rate |
| Valid no-fault sequence | Displayed 0 faults and 5 hits, with 100.00% hit rate |
| Menu options 1-5 and 0 | FIFO, LRU, Optimal, compare, and new input executed; exit terminated normally |

The repeated-page test showed the first access as a fault and the remaining four accesses as hits. The single-frame test replaced the resident page on every non-identical request, producing five faults.

## 18. Sample Inputs and Outputs

### Team sample

```text
Page reference string: 7 0 1 2 0 3 0 4 2 3 0 3 2
Number of frames (1-10): 3
Choice: 4
```

```text
=== Comparison (frames = 3, references = 13) ===
Algorithm   Faults   Hits
FIFO        10      3
LRU         9       4
Optimal     7       6
```

### Display sample

```text
Step    Page    Frame 1    Frame 2    Frame 3    Status
1       1       1          -1         -1         FAULT
2       1       1          -1         -1         HIT
```

## 19. Results and Discussion

The team sequence confirms the intended relationship among the algorithms: FIFO has the most faults, LRU has an intermediate count, and Optimal has the fewest. Dynamic frame tables correctly show `-1` for unused locations. The display summary matches the step flags rather than independently rerunning or changing the algorithms.

No algorithm logic was changed during Member 4 integration.

## 20. Limitations

- The simulator processes page numbers only and does not model memory addresses or page-table state.
- Input is limited to 1-100 references and 1-10 frames by the existing menu.
- Optimal is an offline algorithm and is used for comparison; it cannot be a practical demand-paging policy when future requests are unknown.
- The implementation does not display execution timing or I/O delay.
- Disk swap and resident-set management are not modeled.

## 21. Conclusion

The project now contains a complete shared display implementation that works with the existing algorithm result vectors. It dynamically creates frame columns, validates inconsistent data, handles empty sequences, and reports accurate fault and hit percentages. Compilation and the tested menu and algorithm scenarios passed. Member 3's existing Optimal and comparison implementations remain intact.

## 22. Individual Team Contributions

- Member 1: project structure and console input/menu support.
- Member 2: FIFO and LRU implementations.
- Member 3: Optimal algorithm and side-by-side comparison.
- Member 4: `display.cpp` presentation, data validation, summary statistics, integration cleanup, testing, and this report.
