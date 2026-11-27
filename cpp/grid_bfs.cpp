// grid_bfs.cpp — 4-dir and 8-dir 2D grid BFS: single-source & multi-source
// shortest paths, blocked cells, path/step reconstruction.
// Time: O(R*C)  Space: O(R*C)

#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>

// 4-directional moves: up, down, left, right
static const int DR4[] = {-1, 1, 0, 0};
static const int DC4[] = {0, 0, -1, 1};

// 8-directional moves (adds diagonals)
static const int DR8[] = {-1, -1, -1, 0, 0, 1, 1, 1};
static const int DC8[] = {-1,  0,  1,-1, 1,-1, 0, 1};

// Checks if (r, c) is within bounds [0..rows) x [0..cols).
inline bool inBounds(int r, int c, int rows, int cols) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

// Single-source 4-dir BFS.
// grid[r][c] == 0 means walkable; non-zero is blocked.
// Returns dist[r][c] = min steps from (sr,sc), or -1 if unreachable.
// parent[r][c] = {pr, pc} for path reconstruction; {-1,-1} at source.
std::vector<std::vector<int>> gridBFS4(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    std::vector<std::vector<std::pair<int,int>>>* parent = nullptr)
{
    int R = (int)grid.size(), C = (int)grid[0].size();
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    if (parent) {
        *parent = std::vector<std::vector<std::pair<int,int>>>(
            R, std::vector<std::pair<int,int>>(C, {-1,-1}));
    }
    if (grid[sr][sc] != 0) return dist;
    dist[sr][sc] = 0;
    std::queue<std::pair<int,int>> q;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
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

// Single-source 8-dir BFS.
std::vector<std::vector<int>> gridBFS8(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    std::vector<std::vector<std::pair<int,int>>>* parent = nullptr)
{
    int R = (int)grid.size(), C = (int)grid[0].size();
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    if (parent) {
        *parent = std::vector<std::vector<std::pair<int,int>>>(
            R, std::vector<std::pair<int,int>>(C, {-1,-1}));
    }
    if (grid[sr][sc] != 0) return dist;
    dist[sr][sc] = 0;
    std::queue<std::pair<int,int>> q;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 8; d++) {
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

// Multi-source 4-dir BFS: seeds all sources simultaneously at distance 0.
// sources = list of {row, col} starting points (must be walkable cells).
// Returns dist[r][c] = distance to nearest source, or -1 if unreachable.
std::vector<std::vector<int>> multiSourceBFS4(
    const std::vector<std::vector<int>>& grid,
    const std::vector<std::pair<int,int>>& sources)
{
    int R = (int)grid.size(), C = (int)grid[0].size();
    std::vector<std::vector<int>> dist(R, std::vector<int>(C, -1));
    std::queue<std::pair<int,int>> q;
    for (auto [sr, sc] : sources) {
        if (inBounds(sr, sc, R, C) && grid[sr][sc] == 0 && dist[sr][sc] == -1) {
            dist[sr][sc] = 0;
            q.push({sr, sc});
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + DR4[d], nc = c + DC4[d];
            if (inBounds(nr, nc, R, C) && grid[nr][nc] == 0 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// Reconstruct path from source to (er, ec) using the parent table.
// Returns list of cells from source to target, or empty if unreachable.
std::vector<std::pair<int,int>> gridReconstructPath(
    const std::vector<std::vector<std::pair<int,int>>>& parent,
    int er, int ec)
{
    std::vector<std::pair<int,int>> path;
    int r = er, c = ec;
    while (parent[r][c].first != -1) {
        path.push_back({r, c});
        auto [pr, pc] = parent[r][c];
        r = pr; c = pc;
    }
    path.push_back({r, c}); // source
    std::reverse(path.begin(), path.end());
    return path;
}
