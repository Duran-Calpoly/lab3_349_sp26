#include "algorithms.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

static std::vector<int> makeRandomVector(int n, int seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(1, 1000000);

    std::vector<int> values(n);
    for (int i = 0; i < n; i++) {
        values[i] = dist(rng);
    }
    return values;
}

static double measureMillisecondsQuadratic(const std::vector<int>& values) {
    auto start = std::chrono::high_resolution_clock::now();
    volatile int ans = lisQuadraticDP(values).length;
    (void)ans;
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

static double measureMillisecondsNLogN(const std::vector<int>& values) {
    auto start = std::chrono::high_resolution_clock::now();
    volatile int ans = lisNLogN(values).length;
    (void)ans;
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

int main() {
    std::vector<int> sizes = {100, 500, 1000, 2000, 4000, 8000};

    std::cout << "=== LIS Runtime Comparison ===\n";
    std::cout << "Primary Measurement: Runtime\n\n";

    std::cout << std::left
              << std::setw(12) << "n"
              << std::setw(20) << "O(n^2) DP (ms)"
              << std::setw(20) << "O(n log n) (ms)"
              << "\n";

    std::cout << std::string(52, '-') << "\n";

    for (int n : sizes) {
        std::vector<int> values = makeRandomVector(n, 349 + n);

        double t1 = measureMillisecondsQuadratic(values);
        double t2 = measureMillisecondsNLogN(values);

        std::cout << std::left
                  << std::setw(12) << n
                  << std::setw(20) << std::fixed << std::setprecision(3) << t1
                  << std::setw(20) << std::fixed << std::setprecision(3) << t2
                  << "\n";
    }

    std::cout << "\nQuestions to think about:\n";
    std::cout << "1. Why do both algorithms return the same answer but take different amounts of time?\n";
    std::cout << "2. Why does the gap become more obvious as n increases?\n";
    std::cout << "3. What does the faster algorithm do differently from the quadratic DP approach?\n";

    return 0;
}