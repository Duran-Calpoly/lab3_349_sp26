#include "algorithms.h"

#include <cassert>
#include <iostream>
#include <vector>

static void testUSCoins() {
    std::vector<int> us = {1, 5, 10, 25};

    CoinChangeResult greedy = greedyCoinChange(us, 63);
    CoinChangeResult optimal = optimalCoinChangeDP(us, 63);

    assert(greedy.possible);
    assert(optimal.possible);
    assert(greedy.coinCount == 6);
    assert(optimal.coinCount == 6);
}

static void testCanonicalFailureExample() {
    std::vector<int> bad = {1, 3, 4};

    CoinChangeResult greedy = greedyCoinChange(bad, 6);
    CoinChangeResult optimal = optimalCoinChangeDP(bad, 6);

    assert(greedy.possible);
    assert(optimal.possible);

    // Greedy: 4 + 1 + 1 = 3 coins
    assert(greedy.coinCount == 3);

    // Optimal: 3 + 3 = 2 coins
    assert(optimal.coinCount == 2);
}

static void testSmallValues() {
    std::vector<int> coins = {1, 3, 4};

    for (int target = 0; target <= 20; target++) {
        CoinChangeResult greedy = greedyCoinChange(coins, target);
        CoinChangeResult optimal = optimalCoinChangeDP(coins, target);

        assert(greedy.possible == optimal.possible);

        // Since denomination 1 exists, all nonnegative targets should be possible.
        assert(greedy.possible);
        assert(optimal.possible);
    }
}

int main() {
    testUSCoins();
    testCanonicalFailureExample();
    testSmallValues();

    std::cout << "All tests passed.\n";
    return 0;
}