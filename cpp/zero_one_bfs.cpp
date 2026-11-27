// zero_one_bfs.cpp — O(V+E) deque-based 0-1 BFS for graphs/grids where
// edge weights are strictly 0 or 1. Push 0-weight edges to front, 1-weight to back.
// Time: O(V+E)  Space: O(V)

#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>

using Edge01 = std::pair<int, int>;
using Graph01 = std::vector<std::vector<Edge01>>;

static const long long INF01 = 4e18;

// 0-1 BFS from source `src` on `n`-vertex graph (0-indexed).
// Validates graph size, vertex bounds, and weights in {0, 1}.
std::vector<long long> zeroOneBFS(const Graph01& adj, int src, int n) {
    if (n <= 0 || adj.size() != static_cast<size_t>(n) || src < 0 || src >= n) {
        throw std::invalid_argument("Invalid graph size or source vertex");
    }
    for (int u = 0; u < n; ++u) {
        for (const auto& [v, w] : adj[u]) {
            if (v < 0 || v >= n || (w != 0 && w != 1)) {
                throw std::invalid_argument("Invalid neighbor or non-binary edge weight");
            }
        }
    }

    std::vector<long long> dist(n, INF01);
    dist[src] = 0;
    std::deque<int> dq;
    dq.push_back(src);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (const auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else        dq.push_back(v);
            }
        }
    }
    return dist;
}

// 0-1 BFS on a 2D grid. grid[r][c] == 0 is walkable; moveCost[r][c] must be 0 or 1.
// Validates rectangularity (including zero-width grids) and matching moveCost dimensions.
// Returns {} for empty or zero-width grids. Throws std::invalid_argument on malformed inputs
// or out-of-bounds source coordinates on non-empty grids.
std::vector<std::vector<long long>> gridZeroOneBFS(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    const std::vector<std::vector<int>>& moveCost)
{
    int R = static_cast<int>(grid.size());
    int C = R > 0 ? static_cast<int>(grid[0].size()) : 0;

    if (static_cast<int>(moveCost.size()) != R) {
        throw std::invalid_argument("Mismatched grid and moveCost row count");
    }
    for (int r = 0; r < R; ++r) {
        if (static_cast<int>(grid[r].size()) != C ||
            static_cast<int>(moveCost[r].size()) != C) {
            throw std::invalid_argument("Non-rectangular grid or moveCost");
        }
        for (int c = 0; c < C; ++c) {
            if (moveCost[r][c] != 0 && moveCost[r][c] != 1) {
                throw std::invalid_argument("moveCost entries must be 0 or 1");
            }
        }
    }

    if (R == 0 || C == 0) {
        return {};
    }
    if (sr < 0 || sr >= R || sc < 0 || sc >= C) {
        throw std::invalid_argument("Source coordinates out of bounds");
    }

    std::vector<std::vector<long long>> dist(R, std::vector<long long>(C, INF01));
    if (grid[sr][sc] != 0) {
        return dist;
    }

    dist[sr][sc] = 0;
    std::deque<std::pair<int, int>> dq;
    dq.push_back({sr, sc});
    static const int DR[] = {-1, 1, 0, 0};
    static const int DC[] = {0, 0, -1, 1};
    while (!dq.empty()) {
        auto [r, c] = dq.front();
        dq.pop_front();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] != 0) continue;
            long long nd = dist[r][c] + moveCost[nr][nc];
            if (nd < dist[nr][nc]) {
                dist[nr][nc] = nd;
                if (moveCost[nr][nc] == 0) dq.push_front({nr, nc});
                else                        dq.push_back({nr, nc});
            }
        }
    }
    return dist;
}
