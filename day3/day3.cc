#include "algorithms.h"

#include <iomanip>
#include <iostream>
#include <vector>

static double bytesToMB(std::size_t bytes) {
    return static_cast<double>(bytes) / (1024.0 * 1024.0);
}

int main() {
    // Fixed number of items, increasing capacity
    std::vector<KnapsackItem> items = {
        {2, 3}, {3, 4}, {4, 8}, {5, 8}, {9, 10},
        {7, 7}, {6, 6}, {8, 9}, {10, 12}, {11, 14}
    };

    std::vector<int> capacities = {100, 1000, 5000, 10000, 25000, 50000, 100000};

    std::cout << "=== 0/1 Knapsack Memory Measurement ===\n";
    std::cout << "Primary Measurement: Memory Used by the DP Table\n\n";

    std::cout << std::left
              << std::setw(12) << "Items"
              << std::setw(14) << "Capacity"
              << std::setw(18) << "Rows x Cols"
              << std::setw(18) << "Bytes"
              << std::setw(18) << "Approx MB"
              << "\n";

    std::cout << std::string(80, '-') << "\n";

    for (int capacity : capacities) {
        const std::size_t rows = items.size() + 1;
        const std::size_t cols = static_cast<std::size_t>(capacity) + 1;
        const std::size_t bytes = estimateKnapsackTableBytes(items.size(), capacity);

        std::cout << std::left
                  << std::setw(12) << items.size()
                  << std::setw(14) << capacity
                  << std::setw(18) << (std::to_string(rows) + " x " + std::to_string(cols))
                  << std::setw(18) << bytes
                  << std::setw(18) << std::fixed << std::setprecision(3) << bytesToMB(bytes)
                  << "\n";
    }

    std::cout << "\nNow computing one sample instance so you can inspect a real DP table...\n\n";

    const int sampleCapacity = 20;
    KnapsackResult sample = knapsack01(items, sampleCapacity);

    std::cout << "Sample capacity: " << sampleCapacity << "\n";
    std::cout << "Optimal value: " << sample.optimalValue << "\n";
    std::cout << "Sample table dimensions: "
              << sample.table.size() << " x " << sample.table[0].size() << "\n";

    std::cout << "\nQuestions to think about:\n";
    std::cout << "1. Why does memory grow when capacity grows, even if the number of items stays fixed?\n";
    std::cout << "2. Why is this algorithm called pseudo-polynomial?\n";
    std::cout << "3. At what table size would this approach start becoming uncomfortable on a real machine?\n";

    return 0;
}