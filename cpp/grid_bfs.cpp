// grid_bfs.cpp — 4-dir and 8-dir 2D grid BFS: single-source & multi-source
// shortest paths, blocked cells, path/step reconstruction.
// Time: O(R*C)  Space: O(R*C)

#include <algorithm>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

static const int DR4[] = {-1, 1, 0, 0};
static const int DC4[] = {0, 0, -1, 1};

static const int DR8[] = {-1, -1, -1, 0, 0, 1, 1, 1};
static const int DC8[] = {-1,  0,  1,-1, 1,-1, 0, 1};

inline bool inBounds(int r, int c, int rows, int cols) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

inline void validateGridRect(const std::vector<std::vector<int>>& grid, int& rows, int& cols) {
    rows = static_cast<int>(grid.size());
    cols = rows > 0 ? static_cast<int>(grid[0].size()) : 0;
    for (int r = 1; r < rows; ++r) {
        if (static_cast<int>(grid[r].size()) != cols) {
            throw std::invalid_argument("Non-rectangular grid");
        }
    }
}

// Single-source 4-dir BFS. grid[r][c] == 0 is walkable; non-zero is blocked.
std::vector<std::vector<int>> gridBFS4(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    std::vector<std::vector<std::pair<int, int>>>* parent = nullptr)
{
    int R = 0, C = 0;
    validateGridRect(grid, R, C);
    if (R == 0 || C == 0) {
        if (parent) parent->clear();
        return {};
    }
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    if (parent) {
        parent->assign(R, std::vector<std::pair<int, int>>(C, {-1, -1}));
    }
    if (!inBounds(sr, sc, R, C) || grid[sr][sc] != 0) return dist;

    dist[sr][sc] = 0;
    std::queue<std::pair<int, int>> q;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR4[d], nc = c + DC4[d];
            if (inBounds(nr, nc, R, C) && grid[nr][nc] == 0 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                if (parent) (*parent)[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// Single-source 8-dir BFS. grid[r][c] == 0 is walkable; non-zero is blocked.
std::vector<std::vector<int>> gridBFS8(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    std::vector<std::vector<std::pair<int, int>>>* parent = nullptr)
{
    int R = 0, C = 0;
    validateGridRect(grid, R, C);
    if (R == 0 || C == 0) {
        if (parent) parent->clear();
        return {};
    }
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    if (parent) {
        parent->assign(R, std::vector<std::pair<int, int>>(C, {-1, -1}));
    }
    if (!inBounds(sr, sc, R, C) || grid[sr][sc] != 0) return dist;

    dist[sr][sc] = 0;
    std::queue<std::pair<int, int>> q;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 8; ++d) {
            int nr = r + DR8[d], nc = c + DC8[d];
            if (inBounds(nr, nc, R, C) && grid[nr][nc] == 0 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                if (parent) (*parent)[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// Multi-source 4-dir BFS: seeds all valid walkable sources at distance 0.
std::vector<std::vector<int>> multiSourceBFS4(
    const std::vector<std::vector<int>>& grid,
    const std::vector<std::pair<int, int>>& sources)
{
    int R = 0, C = 0;
    validateGridRect(grid, R, C);
    if (R == 0 || C == 0) return {};

    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    std::queue<std::pair<int, int>> q;
    for (auto [sr, sc] : sources) {
        if (inBounds(sr, sc, R, C) && grid[sr][sc] == 0 && dist[sr][sc] == -1) {
            dist[sr][sc] = 0;
            q.push({sr, sc});
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR4[d], nc = c + DC4[d];
            if (inBounds(nr, nc, R, C) && grid[nr][nc] == 0 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// Reconstruct path from source to (er, ec) using parent table.
// Returns empty vector if target is out of bounds or (when sr, sc provided) unreachable.
std::vector<std::pair<int, int>> gridReconstructPath(
    const std::vector<std::vector<std::pair<int, int>>>& parent,
    int er, int ec,
    int sr = -1, int sc = -1)
{
    int R = static_cast<int>(parent.size());
    int C = R > 0 ? static_cast<int>(parent[0].size()) : 0;
    if (!inBounds(er, ec, R, C)) return {};

    std::vector<std::pair<int, int>> path;
    int r = er, c = ec;
    int maxSteps = R * C;
    while (maxSteps-- > 0 && inBounds(r, c, R, C) && parent[r][c].first != -1) {
        path.push_back({r, c});
        auto [pr, pc] = parent[r][c];
        r = pr;
        c = pc;
    }
    if (!inBounds(r, c, R, C)) return {};
    if (sr != -1 && sc != -1 && (r != sr || c != sc)) return {};
    path.push_back({r, c});
    std::reverse(path.begin(), path.end());
    return path;
}
