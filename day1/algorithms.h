#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

struct CoinChangeResult {
    bool possible;
    int coinCount;
    std::vector<int> coinsUsed;
};

// Greedy coin change:
// repeatedly take the largest coin that does not exceed the remaining amount.
CoinChangeResult greedyCoinChange(const std::vector<int>& denominations, int target);

// Optimal minimum-coin change using dynamic programming.
// Used to compare greedy against the true optimum.
CoinChangeResult optimalCoinChangeDP(const std::vector<int>& denominations, int target);

// Utility function for printing a result.
void printCoinChangeResult(const CoinChangeResult& result);

#endif