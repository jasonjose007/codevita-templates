// dijkstra.cpp — O((V+E) log V) Dijkstra with long long weights,
// overflow-safe INF, input validation, and optional parent tracking.
// Time: O((V+E) log V)  Space: O(V+E)

#include <algorithm>
#include <climits>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

using Edge = std::pair<int, long long>;
using Graph = std::vector<std::vector<Edge>>;

static const long long INF = 4e18; // safely below LLONG_MAX

// Run Dijkstra from source `src` on graph with `n` vertices (0-indexed).
// Validates n >= 0, g.size() == n, 0 <= src < n, 0 <= v < n, and w >= 0.
std::vector<long long> dijkstra(
    const Graph& g,
    int src,
    int n,
    std::vector<int>* parent = nullptr)
{
    if (n <= 0 || g.size() != static_cast<size_t>(n) || src < 0 || src >= n) {
        throw std::invalid_argument("Invalid graph size or source vertex");
    }
    for (int u = 0; u < n; ++u) {
        for (const auto& [v, w] : g[u]) {
            if (v < 0 || v >= n || w < 0) {
                throw std::invalid_argument("Invalid neighbor or negative edge weight");
            }
        }
    }

    std::vector<long long> dist(n, INF);
    if (parent) {
        parent->assign(n, -1);
    }

    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<std::pair<long long, int>>> pq;

    dist[src] = 0;
    pq.push({0LL, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (const auto& [v, w] : g[u]) {
            if (dist[u] < INF && w <= INF - dist[u] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (parent) (*parent)[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// Reconstruct shortest path from src to dst using parent array.
// Returns [src, ..., dst], or {} if unreachable. Validates src and dst bounds.
std::vector<int> dijkstraPath(
    const std::vector<int>& parent,
    int src, int dst)
{
    int n = static_cast<int>(parent.size());
    if (src < 0 || src >= n || dst < 0 || dst >= n) {
        throw std::out_of_range("Source or destination vertex out of range");
    }
    if (parent[dst] == -1 && dst != src) return {};

    std::vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == src) break;
    }
    std::reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}
