#include "algorithms.h"

#include <cassert>
#include <iostream>
#include <vector>

static void testBaseCases() {
    std::vector<int> empty;
    assert(lisQuadraticDP(empty).length == 0);
    assert(lisNLogN(empty).length == 0);

    std::vector<int> one = {42};
    assert(lisQuadraticDP(one).length == 1);
    assert(lisNLogN(one).length == 1);
}

static void testKnownExample() {
    std::vector<int> values = {7, 12, 14, 2, 4, 6, 17, 5};
    assert(lisQuadraticDP(values).length == 4);
    assert(lisNLogN(values).length == 4);
}

static void testAgreement() {
    std::vector<std::vector<int>> tests = {
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {4, 8, 5, 6, 12, 12, 20, 18, 7, 19, 21, 2},
        {3, 10, 2, 1, 20},
        {50, 3, 10, 7, 40, 80}
    };

    for (const auto& values : tests) {
        assert(lisQuadraticDP(values).length == lisNLogN(values).length);
    }
}

int main() {
    testBaseCases();
    testKnownExample();
    testAgreement();

    std::cout << "All tests passed.\n";
    return 0;
}