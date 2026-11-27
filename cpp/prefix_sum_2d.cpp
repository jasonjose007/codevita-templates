// prefix_sum_2d.cpp — 2D prefix sum struct with O(1) inclusive submatrix
// sum queries [r1..r2, c1..c2] after O(R*C) build.
// Time: O(R*C) build, O(1) query  Space: O(R*C)

#include <stdexcept>
#include <vector>

struct PrefixSum2D {
    int R, C;
    std::vector<std::vector<long long>> psum;

    // Build prefix sum from a rectangular 2D grid (0-indexed).
    // Throws std::invalid_argument if rows have inconsistent sizes.
    explicit PrefixSum2D(const std::vector<std::vector<long long>>& grid) {
        R = static_cast<int>(grid.size());
        C = R > 0 ? static_cast<int>(grid[0].size()) : 0;
        for (int r = 1; r < R; ++r) {
            if (static_cast<int>(grid[r].size()) != C) {
                throw std::invalid_argument("Non-rectangular grid in PrefixSum2D");
            }
        }
        psum.assign(R + 1, std::vector<long long>(C + 1, 0LL));
        for (int i = 1; i <= R; ++i) {
            for (int j = 1; j <= C; ++j) {
                psum[i][j] = grid[i - 1][j - 1]
                           + psum[i - 1][j]
                           + psum[i][j - 1]
                           - psum[i - 1][j - 1];
            }
        }
    }

    // Query sum of submatrix [r1..r2][c1..c2] (all 0-indexed, inclusive).
    // Throws std::out_of_range if coordinates are invalid.
    long long query(int r1, int c1, int r2, int c2) const {
        if (r1 < 0 || r1 > r2 || r2 >= R || c1 < 0 || c1 > c2 || c2 >= C) {
            throw std::out_of_range("Submatrix query indices out of range");
        }
        ++r1; ++c1; ++r2; ++c2;
        return psum[r2][c2]
             - psum[r1 - 1][c2]
             - psum[r2][c1 - 1]
             + psum[r1 - 1][c1 - 1];
    }
};
