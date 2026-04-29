#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <utility>

struct VertexCoverResult {
    int size;
};

VertexCoverResult minVertexCoverBruteForce(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges
);

VertexCoverResult minVertexCoverTreeDP(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges,
    int root = 0
);

std::vector<std::pair<int, int>> makePathTree(int numVertices);
std::vector<std::pair<int, int>> makeBinaryTree(int numVertices);

#endif