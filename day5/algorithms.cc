#include "algorithms.h"

#include <algorithm>

LISResult lisQuadraticDP(const std::vector<int>& values) {
    if (values.empty()) {
        return {0};
    }

    const int n = static_cast<int>(values.size());
    std::vector<int> dp(n, 1);

    int best = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (values[j] < values[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > best) {
            best = dp[i];
        }
    }

    return {best};
}

LISResult lisNLogN(const std::vector<int>& values) {
    std::vector<int> tails;

    for (int x : values) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }

    return {static_cast<int>(tails.size())};
}