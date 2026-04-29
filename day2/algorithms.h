#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

struct FibResult {
    long long value;
    long long functionCalls;
};

// Naive recursive Fibonacci
FibResult fibonacciNaive(int n);

// Memoized recursive Fibonacci
FibResult fibonacciMemoized(int n);

// Bottom-up dynamic programming Fibonacci
FibResult fibonacciBottomUp(int n);

#endif