#include "algorithms.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>

static double measureBruteForceMs(int n, const std::vector<std::pair<int, int>>& edges) {
    auto start = std::chrono::high_resolution_clock::now();
    volatile int ans = minVertexCoverBruteForce(n, edges).size;
    (void)ans;
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

static double measureTreeDPms(int n, const std::vector<std::pair<int, int>>& edges) {
    auto start = std::chrono::high_resolution_clock::now();
    volatile int ans = minVertexCoverTreeDP(n, edges).size;
    (void)ans;
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

int main() {
    std::vector<int> sizes = {5, 8, 10, 12, 14, 16, 18, 20};

    std::cout << "=== Minimum Vertex Cover on Trees ===\n";
    std::cout << "Primary Measurement: Runtime\n\n";

    std::cout << "Path Trees\n";
    std::cout << std::left
              << std::setw(10) << "n"
              << std::setw(20) << "Brute Force (ms)"
              << std::setw(20) << "Tree DP (ms)"
              << "\n";
    std::cout << std::string(50, '-') << "\n";

    for (int n : sizes) {
        auto edges = makePathTree(n);

        double bruteMs = measureBruteForceMs(n, edges);
        double dpMs = measureTreeDPms(n, edges);

        std::cout << std::left
                  << std::setw(10) << n
                  << std::setw(20) << std::fixed << std::setprecision(3) << bruteMs
                  << std::setw(20) << std::fixed << std::setprecision(3) << dpMs
                  << "\n";
    }

    std::cout << "\nBinary Trees\n";
    std::cout << std::left
              << std::setw(10) << "n"
              << std::setw(20) << "Brute Force (ms)"
              << std::setw(20) << "Tree DP (ms)"
              << "\n";
    std::cout << std::string(50, '-') << "\n";

    for (int n : sizes) {
        auto edges = makeBinaryTree(n);

        double bruteMs = measureBruteForceMs(n, edges);
        double dpMs = measureTreeDPms(n, edges);

        std::cout << std::left
                  << std::setw(10) << n
                  << std::setw(20) << std::fixed << std::setprecision(3) << bruteMs
                  << std::setw(20) << std::fixed << std::setprecision(3) << dpMs
                  << "\n";
    }

    std::cout << "\nQuestions to think about:\n";
    std::cout << "1. Why does brute force break down so quickly as n grows?\n";
    std::cout << "2. Why does the tree-DP solution remain practical?\n";
    std::cout << "3. What structural property of trees makes this dynamic program possible?\n";

    return 0;
}