#include "algorithms.h"

#include <cassert>
#include <iostream>
#include <vector>

static void testExampleInstance() {
    std::vector<KnapsackItem> items = {
        {2, 1},
        {2, 3},
        {3, 4},
        {5, 3}
    };

    KnapsackResult result = knapsack01(items, 8);

    assert(result.optimalValue == 8);
    assert(result.table.size() == items.size() + 1);
    assert(result.table[0].size() == 9);
}

static void testBaseCases() {
    std::vector<KnapsackItem> noItems;
    KnapsackResult result1 = knapsack01(noItems, 10);
    assert(result1.optimalValue == 0);

    std::vector<KnapsackItem> items = {
        {4, 7},
        {5, 10}
    };
    KnapsackResult result2 = knapsack01(items, 0);
    assert(result2.optimalValue == 0);
}

static void testEstimateBytes() {
    std::size_t bytes = estimateKnapsackTableBytes(4, 8);
    // (4+1)*(8+1)*sizeof(int)
    assert(bytes == 5 * 9 * sizeof(int));
}

int main() {
    testExampleInstance();
    testBaseCases();
    testEstimateBytes();

    std::cout << "All tests passed.\n";
    return 0;
}