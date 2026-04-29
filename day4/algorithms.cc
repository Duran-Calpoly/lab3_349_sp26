#include "algorithms.h"

EditDistanceResult levenshteinDistance(const std::string& a, const std::string& b) {
    const int n = static_cast<int>(a.size());
    const int m = static_cast<int>(b.size());

    std::vector<std::vector<int>> table(
        n + 1,
        std::vector<int>(m + 1, 0)
    );

    long long cellsFilled = 0;

    for (int i = 0; i <= n; i++) {
        table[i][0] = i;
        cellsFilled++;
    }

    for (int j = 1; j <= m; j++) {
        table[0][j] = j;
        cellsFilled++;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            const int insertion = table[i][j - 1] + 1;
            const int deletion = table[i - 1][j] + 1;
            const int substitution = table[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1);

            int best = insertion;
            if (deletion < best) {
                best = deletion;
            }
            if (substitution < best) {
                best = substitution;
            }

            table[i][j] = best;
            cellsFilled++;
        }
    }

    EditDistanceResult result;
    result.distance = table[n][m];
    result.cellsFilled = cellsFilled;
    result.table = std::move(table);
    return result;
}

long long countEditDistanceCells(std::size_t lenA, std::size_t lenB) {
    return static_cast<long long>(lenA + 1) * static_cast<long long>(lenB + 1);
}