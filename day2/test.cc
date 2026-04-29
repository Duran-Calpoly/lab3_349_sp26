#include "algorithms.h"

#include <cassert>
#include <iostream>

static void testBaseCases() {
    FibResult n0 = fibonacciNaive(0);
    FibResult m0 = fibonacciMemoized(0);
    FibResult b0 = fibonacciBottomUp(0);

    assert(n0.value == 0);
    assert(m0.value == 0);
    assert(b0.value == 0);

    FibResult n1 = fibonacciNaive(1);
    FibResult m1 = fibonacciMemoized(1);
    FibResult b1 = fibonacciBottomUp(1);

    assert(n1.value == 1);
    assert(m1.value == 1);
    assert(b1.value == 1);
}

static void testKnownValues() {
    for (int n = 0; n <= 15; n++) {
        FibResult naive = fibonacciNaive(n);
        FibResult memo = fibonacciMemoized(n);
        FibResult bottom = fibonacciBottomUp(n);

        assert(naive.value == memo.value);
        assert(memo.value == bottom.value);
    }

    assert(fibonacciNaive(10).value == 55);
    assert(fibonacciMemoized(10).value == 55);
    assert(fibonacciBottomUp(10).value == 55);

    assert(fibonacciNaive(15).value == 610);
    assert(fibonacciMemoized(15).value == 610);
    assert(fibonacciBottomUp(15).value == 610);
}

static void testCallBehavior() {
    FibResult naive = fibonacciNaive(10);
    FibResult memo = fibonacciMemoized(10);
    FibResult bottom = fibonacciBottomUp(10);

    assert(naive.functionCalls > memo.functionCalls);
    assert(naive.functionCalls > bottom.functionCalls);
}

int main() {
    testBaseCases();
    testKnownValues();
    testCallBehavior();

    std::cout << "All tests passed.\n";
    return 0;
}