#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

struct LISResult {
    int length;
};

LISResult lisQuadraticDP(const std::vector<int>& values);
LISResult lisNLogN(const std::vector<int>& values);

#endif