#include "SortAnalyzer.h"
#include <vector>
#include <iomanip>
#include <string>

int main() {
    
    const int TEST_SIZES[] = {1, 10, 100, 1000};
    
    SortAnalyzer analyzer;
    std::vector<TestResult> results;

    std::cout << "--- Linked List Sorting Efficiency Comparison ---\n";
    std::cout << "Selection Sort: O(N^2) | Merge Sort: O(N log N)\n\n";

    // Print Header
    std::cout << std::left << std::setw(10) << "Size"
              << std::setw(25) << "Selection Sort Time"
              << std::setw(25) << "Merge Sort Time" << "\n";
    std::cout << std::string(60, '-') << "\n";


    // ----------------------------------------------------
    // Use Case 1: Testing Small Lists (N=1, N=10)
    // ----------------------------------------------------
    std::cout << "\n*** Use Case 1: Small Lists (N=1, N=10) ***\n";
    analyzer.measureAndRun(TEST_SIZES[0], results); // N=1
    analyzer.measureAndRun(TEST_SIZES[1], results); // N=10

    // ----------------------------------------------------
    // Use Case 2: Testing Medium List (N=100)
    // ----------------------------------------------------
    std::cout << "\n*** Use Case 2: Medium List (N=100) ***\n";
    analyzer.measureAndRun(TEST_SIZES[2], results); // N=100

    // ----------------------------------------------------
    // Use Case 3: Testing Large List (N=1000)
    // ----------------------------------------------------
    std::cout << "\n*** Use Case 3: Large List (N=1000) ***\n";
    analyzer.measureAndRun(TEST_SIZES[3], results); // N=1000

    // ----------------------------------------------------
    // Final Summary Table for Graphing
    // ----------------------------------------------------
    std::cout << "\n\n--- Final Summary Table (N vs Time Graph Data) ---\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << std::left << std::setw(10) << "N"
              << std::setw(25) << "Selection Sort Time (ms)"
              << std::setw(25) << "Merge Sort Time (ms)" << "\n";
    std::cout << std::string(60, '-') << "\n";

    for (const auto& res : results) {
        std::cout << std::left << std::setw(10) << res.N
                  << std::setw(25) << (std::to_string(res.selectionTime) + " ms")
                  << std::setw(25) << (std::to_string(res.mergeTime) + " ms") << "\n";
    }

    std::cout << std::string(60, '=') << "\n";
    std::cout << "\nProgram finished. Data for graphing is above.\n";
    
    return 0;
}