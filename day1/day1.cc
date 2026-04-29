#include "algorithms.h"

#include <iomanip>
#include <iostream>
#include <vector>

static void runExperiment(const std::vector<int>& coins,
                          const std::string& label,
                          int maxTarget) {
    int failures = 0;

    std::cout << "=== " << label << " ===\n";
    std::cout << "Coins: ";
    for (size_t i = 0; i < coins.size(); i++) {
        std::cout << coins[i];
        if (i + 1 < coins.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n\n";

    std::cout << std::left
              << std::setw(10) << "Target"
              << std::setw(15) << "Greedy"
              << std::setw(15) << "Optimal"
              << std::setw(10) << "Match?"
              << "\n";

    std::cout << std::string(50, '-') << "\n";

    for (int target = 1; target <= maxTarget; target++) {
        CoinChangeResult greedy = greedyCoinChange(coins, target);
        CoinChangeResult optimal = optimalCoinChangeDP(coins, target);

        bool match = (greedy.possible == optimal.possible) &&
                     (!greedy.possible || greedy.coinCount == optimal.coinCount);

        if (!match) {
            failures++;
        }

        std::cout << std::left
                  << std::setw(10) << target
                  << std::setw(15) << (greedy.possible ? std::to_string(greedy.coinCount) : "N/A")
                  << std::setw(15) << (optimal.possible ? std::to_string(optimal.coinCount) : "N/A")
                  << std::setw(10) << (match ? "yes" : "NO")
                  << "\n";
    }

    std::cout << "\nMeasurement: number of target values where greedy is wrong = "
              << failures << "\n\n";
}

int main() {
    std::vector<int> usCoins = {1, 5, 10, 25};
    std::vector<int> nonCanonical = {1, 3, 4};

    const int maxTarget = 30;

    runExperiment(usCoins, "U.S. Coins", maxTarget);
    runExperiment(nonCanonical, "Non-Canonical Coins {1,3,4}", maxTarget);

    return 0;
}