#include "algorithms.h"

#include <algorithm>
#include <chrono>
#include <functional>
#include <limits>
#include <stdexcept>

namespace {

bool isVertexCoverMask(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges,
    int mask
) {
    (void)numVertices;
    for (const auto& edge : edges) {
        const int u = edge.first;
        const int v = edge.second;
        const bool covered = ((mask & (1 << u)) != 0) || ((mask & (1 << v)) != 0);
        if (!covered) {
            return false;
        }
    }
    return true;
}

int popcountInt(int x) {
    int count = 0;
    while (x != 0) {
        count += (x & 1);
        x >>= 1;
    }
    return count;
}

std::vector<std::vector<int>> buildAdjList(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges
) {
    std::vector<std::vector<int>> adj(numVertices);
    for (const auto& edge : edges) {
        int u = edge.first;
        int v = edge.second;
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            throw std::invalid_argument("edge contains invalid vertex index");
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return adj;
}

}  // namespace

VertexCoverResult minVertexCoverBruteForce(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges
) {
    if (numVertices < 0) {
        throw std::invalid_argument("numVertices must be nonnegative");
    }
    if (numVertices > 20) {
        throw std::invalid_argument("brute force is limited to very small trees");
    }

    int best = std::numeric_limits<int>::max();
    const int totalMasks = 1 << numVertices;

    for (int mask = 0; mask < totalMasks; mask++) {
        if (isVertexCoverMask(numVertices, edges, mask)) {
            int size = popcountInt(mask);
            if (size < best) {
                best = size;
            }
        }
    }

    return {best == std::numeric_limits<int>::max() ? 0 : best};
}

VertexCoverResult minVertexCoverTreeDP(
    int numVertices,
    const std::vector<std::pair<int, int>>& edges,
    int root
) {
    if (numVertices < 0) {
        throw std::invalid_argument("numVertices must be nonnegative");
    }
    if (numVertices == 0) {
        return {0};
    }
    if (root < 0 || root >= numVertices) {
        throw std::invalid_argument("invalid root");
    }

    std::vector<std::vector<int>> adj = buildAdjList(numVertices, edges);

    std::function<std::pair<int, int>(int, int)> dfs =
        [&](int u, int parent) -> std::pair<int, int> {
            // excludeU = best size if u is excluded
            // includeU = best size if u is included
            int excludeU = 0;
            int includeU = 1;

            for (int v : adj[u]) {
                if (v == parent) {
                    continue;
                }

                auto child = dfs(v, u);
                int excludeV = child.first;
                int includeV = child.second;

                excludeU += includeV;
                includeU += std::min(excludeV, includeV);
            }

            return {excludeU, includeU};
        };

    auto res = dfs(root, -1);
    return {std::min(res.first, res.second)};
}

std::vector<std::pair<int, int>> makePathTree(int numVertices) {
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i + 1 < numVertices; i++) {
        edges.push_back({i, i + 1});
    }
    return edges;
}

std::vector<std::pair<int, int>> makeBinaryTree(int numVertices) {
    std::vector<std::pair<int, int>> edges;
    for (int i = 1; i < numVertices; i++) {
        int parent = (i - 1) / 2;
        edges.push_back({parent, i});
    }
    return edges;
}