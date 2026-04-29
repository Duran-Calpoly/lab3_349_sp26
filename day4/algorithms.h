#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include <vector>

struct EditDistanceResult {
    int distance;
    long long cellsFilled;
    std::vector<std::vector<int>> table;
};

EditDistanceResult levenshteinDistance(const std::string& a, const std::string& b);

long long countEditDistanceCells(std::size_t lenA, std::size_t lenB);

#endif