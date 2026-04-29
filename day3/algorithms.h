#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

struct KnapsackItem {
    int weight;
    int value;
};

struct KnapsackResult {
    int optimalValue;
    std::vector<std::vector<int>> table;
};

KnapsackResult knapsack01(const std::vector<KnapsackItem>& items, int capacity);

std::size_t estimateKnapsackTableBytes(std::size_t numItems, std::size_t capacity);

#endif