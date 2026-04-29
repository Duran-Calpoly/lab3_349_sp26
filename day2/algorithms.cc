#include "algorithms.h"

#include <stdexcept>
#include <vector>

namespace {

long long fibNaiveHelper(int n, long long& calls) {
    calls++;

    if (n < 0) {
        throw std::invalid_argument("n must be nonnegative");
    }

    if (n <= 1) {
        return n;
    }

    return fibNaiveHelper(n - 1, calls) + fibNaiveHelper(n - 2, calls);
}

long long fibMemoHelper(int n, std::vector<long long>& memo, long long& calls) {
    calls++;

    if (n < 0) {
        throw std::invalid_argument("n must be nonnegative");
    }

    if (memo[n] != -1) {
        return memo[n];
    }

    if (n <= 1) {
        memo[n] = n;
        return memo[n];
    }

    memo[n] = fibMemoHelper(n - 1, memo, calls) + fibMemoHelper(n - 2, memo, calls);
    return memo[n];
}

}  // namespace

FibResult fibonacciNaive(int n) {
    if (n < 0) {
        throw std::invalid_argument("n must be nonnegative");
    }

    long long calls = 0;
    long long value = fibNaiveHelper(n, calls);
    return {value, calls};
}

FibResult fibonacciMemoized(int n) {
    if (n < 0) {
        throw std::invalid_argument("n must be nonnegative");
    }

    long long calls = 0;
    std::vector<long long> memo(n + 1, -1);
    long long value = fibMemoHelper(n, memo, calls);
    return {value, calls};
}

FibResult fibonacciBottomUp(int n) {
    if (n < 0) {
        throw std::invalid_argument("n must be nonnegative");
    }

    long long calls = 0;

    if (n == 0) {
        calls = 1;
        return {0, calls};
    }

    if (n == 1) {
        calls = 1;
        return {1, calls};
    }

    std::vector<long long> dp(n + 1, 0);
    dp[0] = 0;
    dp[1] = 1;

    calls = 2;  // counting initialization of base states

    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
        calls++;  // one "subproblem computation" per table entry
    }

    return {dp[n], calls};
}