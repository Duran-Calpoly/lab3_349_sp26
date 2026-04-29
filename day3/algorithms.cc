#include "algorithms.h"

#include <stdexcept>

KnapsackResult knapsack01(const std::vector<KnapsackItem>& items, int capacity) {
    if (capacity < 0) {
        throw std::invalid_argument("capacity must be nonnegative");
    }

    const int n = static_cast<int>(items.size());

    // table[i][w] = best value using first i items with capacity w
    std::vector<std::vector<int>> table(
        n + 1,
        std::vector<int>(capacity + 1, 0)
    );

    for (int i = 1; i <= n; i++) {
        const int itemWeight = items[i - 1].weight;
        const int itemValue = items[i - 1].value;

        for (int w = 0; w <= capacity; w++) {
            table[i][w] = table[i - 1][w];  // do not take item i

            if (itemWeight <= w) {
                const int takeValue = table[i - 1][w - itemWeight] + itemValue;
                if (takeValue > table[i][w]) {
                    table[i][w] = takeValue;
                }
            }
        }
    }

    KnapsackResult result;
    result.optimalValue = table[n][capacity];
    result.table = std::move(table);
    return result;
}

std::size_t estimateKnapsackTableBytes(std::size_t numItems, std::size_t capacity) {
    // (n + 1) rows and (capacity + 1) columns of int
    const std::size_t rows = numItems + 1;
    const std::size_t cols = capacity + 1;
    return rows * cols * sizeof(int);
}