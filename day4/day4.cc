#include "algorithms.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static std::string makeString(char ch, int length) {
    return std::string(length, ch);
}

int main() {
    std::vector<int> lengths = {10, 50, 100, 250, 500, 1000, 2000};

    std::cout << "=== Edit Distance Measurement ===\n";
    std::cout << "Primary Measurement: Number of DP Table Cells Filled\n\n";

    std::cout << std::left
              << std::setw(12) << "|a|"
              << std::setw(12) << "|b|"
              << std::setw(18) << "Distance"
              << std::setw(18) << "Cells Filled"
              << "\n";

    std::cout << std::string(60, '-') << "\n";

    for (int len : lengths) {
        std::string a = makeString('A', len);
        std::string b = makeString('B', len);

        EditDistanceResult result = levenshteinDistance(a, b);

        std::cout << std::left
                  << std::setw(12) << a.size()
                  << std::setw(12) << b.size()
                  << std::setw(18) << result.distance
                  << std::setw(18) << result.cellsFilled
                  << "\n";
    }

    std::cout << "\nNow comparing uneven string lengths...\n\n";

    std::vector<std::pair<int, int>> pairs = {
        {10, 100},
        {50, 200},
        {100, 500},
        {250, 1000}
    };

    std::cout << std::left
              << std::setw(12) << "|a|"
              << std::setw(12) << "|b|"
              << std::setw(18) << "Cells Filled"
              << "\n";

    std::cout << std::string(42, '-') << "\n";

    for (const auto& p : pairs) {
        const int lenA = p.first;
        const int lenB = p.second;

        std::string a = makeString('A', lenA);
        std::string b = makeString('B', lenB);

        EditDistanceResult result = levenshteinDistance(a, b);

        std::cout << std::left
                  << std::setw(12) << lenA
                  << std::setw(12) << lenB
                  << std::setw(18) << result.cellsFilled
                  << "\n";
    }

    std::cout << "\nQuestions to think about:\n";
    std::cout << "1. Why does the work scale with the size of the 2D grid?\n";
    std::cout << "2. Why does doubling both string lengths create much more than double the work?\n";
    std::cout << "3. What does each DP cell represent in the edit-distance table?\n";

    return 0;
}