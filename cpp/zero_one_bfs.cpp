// zero_one_bfs.cpp — O(V+E) deque-based 0-1 BFS for graphs/grids where
// edge weights are either 0 or 1. Push 0-weight edges to front, 1-weight to back.
// Time: O(V+E)  Space: O(V)

#include <vector>
#include <deque>
#include <climits>

// Edge: {neighbor, weight}  (weight must be 0 or 1)
using Edge01 = std::pair<int, int>;
using Graph01 = std::vector<std::vector<Edge01>>;

static const long long INF01 = 4e18;

// 0-1 BFS from source `src` on `n`-vertex graph (0-indexed).
// Returns dist[v] = min cost from src, or INF01 if unreachable.
std::vector<long long> zeroOneBFS(const Graph01& g, int src, int n) {
    std::vector<long long> dist(n, INF01);
    dist[src] = 0;
    std::deque<int> dq;
    dq.push_back(src);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : g[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else        dq.push_back(v);
            }
        }
    }
    return dist;
}

// 0-1 BFS on a 2D grid.
// cost(r, c) returns 0 or 1 for entering cell (r, c).
// grid[r][c] == 0 is walkable; non-zero is blocked.
// Returns dist[r][c] = min cost from (sr,sc), or -1 if unreachable.
std::vector<std::vector<long long>> gridZeroOneBFS(
    const std::vector<std::vector<int>>& grid,
    int sr, int sc,
    const std::vector<std::vector<int>>& moveCost) // moveCost[r][c] = 0 or 1
{
    int R = (int)grid.size(), C = (int)grid[0].size();
    std::vector<std::vector<long long>> dist(R, std::vector<long long>(C, INF01));
    dist[sr][sc] = 0;
    std::deque<std::pair<int,int>> dq;
    dq.push_back({sr, sc});
    static const int DR[] = {-1, 1, 0, 0};
    static const int DC[] = {0, 0, -1, 1};
    while (!dq.empty()) {
        auto [r, c] = dq.front(); dq.pop_front();
        for (int d = 0; d < 4; d++) {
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
