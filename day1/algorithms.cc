#include "algorithms.h"

#include <algorithm>
#include <iostream>
#include <limits>

CoinChangeResult greedyCoinChange(const std::vector<int>& denominations, int target) {
    CoinChangeResult result;
    result.possible = false;
    result.coinCount = 0;
    result.coinsUsed.clear();

    if (target < 0) {
        return result;
    }

    std::vector<int> coins = denominations;
    std::sort(coins.begin(), coins.end(), std::greater<int>());

    int remaining = target;

    for (int coin : coins) {
        while (coin <= remaining) {
            remaining -= coin;
            result.coinsUsed.push_back(coin);
            result.coinCount++;
        }
    }

    result.possible = (remaining == 0);
    if (!result.possible) {
        result.coinCount = -1;
        result.coinsUsed.clear();
    }

    return result;
}

CoinChangeResult optimalCoinChangeDP(const std::vector<int>& denominations, int target) {
    CoinChangeResult result;
    result.possible = false;
    result.coinCount = -1;
    result.coinsUsed.clear();

    if (target < 0) {
        return result;
    }

    const int INF = std::numeric_limits<int>::max() / 4;

    std::vector<int> dp(target + 1, INF);
    std::vector<int> parent(target + 1, -1);

    dp[0] = 0;

    for (int amount = 1; amount <= target; amount++) {
        for (int coin : denominations) {
            if (coin <= amount && dp[amount - coin] != INF) {
                if (dp[amount - coin] + 1 < dp[amount]) {
                    dp[amount] = dp[amount - coin] + 1;
                    parent[amount] = coin;
                }
            }
        }
    }

    if (dp[target] == INF) {
        return result;
    }

    result.possible = true;
    result.coinCount = dp[target];

    int current = target;
    while (current > 0) {
        int coin = parent[current];
        if (coin == -1) {
            result.possible = false;
            result.coinCount = -1;
            result.coinsUsed.clear();
            return result;
        }
        result.coinsUsed.push_back(coin);
        current -= coin;
    }

    return result;
}

void printCoinChangeResult(const CoinChangeResult& result) {
    if (!result.possible) {
        std::cout << "No solution\n";
        return;
    }

    std::cout << "Coin count: " << result.coinCount << "\n";
    std::cout << "Coins used: ";
    for (size_t i = 0; i < result.coinsUsed.size(); i++) {
        std::cout << result.coinsUsed[i];
        if (i + 1 < result.coinsUsed.size()) {
            std::cout << " ";
        }
    }
    std::cout << "\n";
}