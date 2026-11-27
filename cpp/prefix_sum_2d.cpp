// prefix_sum_2d.cpp — 2D prefix sum struct with O(1) inclusive submatrix
// sum queries [r1..r2, c1..c2] after O(R*C) build.
// Time: O(R*C) build, O(1) query  Space: O(R*C)

#include <vector>

struct PrefixSum2D {
    int R, C;
    std::vector<std::vector<long long>> psum;

    // Build prefix sum from a 2D grid (0-indexed, any integer values).
    // psum[i][j] = sum of grid[0..i-1][0..j-1] (1-indexed internally).
    explicit PrefixSum2D(const std::vector<std::vector<long long>>& grid) {
        R = (int)grid.size();
        C = R > 0 ? (int)grid[0].size() : 0;
        psum.assign(R + 1, std::vector<long long>(C + 1, 0));
        for (int i = 1; i <= R; i++)
            for (int j = 1; j <= C; j++)
                psum[i][j] = grid[i-1][j-1]
                           + psum[i-1][j]
                           + psum[i][j-1]
                           - psum[i-1][j-1];
    }

    // Query sum of submatrix [r1..r2][c1..c2] (all 0-indexed, inclusive).
    // Precondition: 0 <= r1 <= r2 < R, 0 <= c1 <= c2 < C.
    long long query(int r1, int c1, int r2, int c2) const {
        ++r1; ++c1; ++r2; ++c2; // convert to 1-indexed
        return psum[r2][c2]
             - psum[r1-1][c2]
             - psum[r2][c1-1]
             + psum[r1-1][c1-1];
    }
};
