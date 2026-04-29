#include "algorithms.h"

#include <cassert>
#include <iostream>

static void testBaseCases() {
    EditDistanceResult r1 = levenshteinDistance("", "");
    assert(r1.distance == 0);
    assert(r1.cellsFilled == 1);

    EditDistanceResult r2 = levenshteinDistance("abc", "");
    assert(r2.distance == 3);
    assert(r2.cellsFilled == 4);

    EditDistanceResult r3 = levenshteinDistance("", "abc");
    assert(r3.distance == 3);
    assert(r3.cellsFilled == 4);
}

static void testKnownExamples() {
    EditDistanceResult r1 = levenshteinDistance("SNOWY", "SUNNY");
    assert(r1.distance == 3);

    EditDistanceResult r2 = levenshteinDistance("kitten", "sitting");
    assert(r2.distance == 3);

    EditDistanceResult r3 = levenshteinDistance("flaw", "lawn");
    assert(r3.distance == 2);
}

static void testCellCounting() {
    EditDistanceResult r = levenshteinDistance("abc", "de");
    assert(r.cellsFilled == countEditDistanceCells(3, 2));
    assert(r.cellsFilled == 12); // (3+1)*(2+1)
}

int main() {
    testBaseCases();
    testKnownExamples();
    testCellCounting();

    std::cout << "All tests passed.\n";
    return 0;
}