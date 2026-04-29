#include "algorithms.h"

#include <cassert>
#include <iostream>
#include <vector>

static void testSmallPath() {
    int n = 4;
    std::vector<std::pair<int, int>> edges = makePathTree(n);

    VertexCoverResult brute = minVertexCoverBruteForce(n, edges);
    VertexCoverResult dp = minVertexCoverTreeDP(n, edges);

    assert(brute.size == 2);
    assert(dp.size == 2);
}

static void testSmallBinaryTree() {
    int n = 7;
    std::vector<std::pair<int, int>> edges = makeBinaryTree(n);

    VertexCoverResult brute = minVertexCoverBruteForce(n, edges);
    VertexCoverResult dp = minVertexCoverTreeDP(n, edges);

    assert(brute.size == dp.size);
}

static void testAgreementOnSeveralSmallTrees() {
    for (int n = 1; n <= 10; n++) {
        auto pathEdges = makePathTree(n);
        auto binaryEdges = makeBinaryTree(n);

        VertexCoverResult brutePath = minVertexCoverBruteForce(n, pathEdges);
        VertexCoverResult dpPath = minVertexCoverTreeDP(n, pathEdges);
        assert(brutePath.size == dpPath.size);

        VertexCoverResult bruteBinary = minVertexCoverBruteForce(n, binaryEdges);
        VertexCoverResult dpBinary = minVertexCoverTreeDP(n, binaryEdges);
        assert(bruteBinary.size == dpBinary.size);
    }
}

int main() {
    testSmallPath();
    testSmallBinaryTree();
    testAgreementOnSeveralSmallTrees();

    std::cout << "All tests passed.\n";
    return 0;
}