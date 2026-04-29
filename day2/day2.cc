#include "algorithms.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> testValues = {5, 10, 15, 20, 25, 30, 35, 40};

    std::cout << "=== Fibonacci Comparison ===\n";
    std::cout << "Primary Measurement: Number of Function Calls\n\n";

    std::cout << std::left
              << std::setw(8)  << "n"
              << std::setw(15) << "Value"
              << std::setw(18) << "Naive Calls"
              << std::setw(18) << "Memo Calls"
              << std::setw(18) << "Bottom-Up Ops"
              << "\n";

    std::cout << std::string(77, '-') << "\n";

    for (int n : testValues) {
        FibResult memo = fibonacciMemoized(n);
        FibResult bottom = fibonacciBottomUp(n);

        std::cout << std::left << std::setw(8) << n;

        if (n <= 40) {
            FibResult naive = fibonacciNaive(n);
            std::cout << std::setw(15) << naive.value
                      << std::setw(18) << naive.functionCalls
                      << std::setw(18) << memo.functionCalls
                      << std::setw(18) << bottom.functionCalls
                      << "\n";
        } else {
            std::cout << std::setw(15) << memo.value
                      << std::setw(18) << "skipped"
                      << std::setw(18) << memo.functionCalls
                      << std::setw(18) << bottom.functionCalls
                      << "\n";
        }
    }

    std::cout << "\n";
    std::cout << "Questions to think about:\n";
    std::cout << "1. Why does the naive recursive version explode in call count?\n";
    std::cout << "2. Why do memoized and bottom-up versions stay small?\n";
    std::cout << "3. Even though all three compute the same recurrence, why do they behave so differently?\n";

    return 0;
}