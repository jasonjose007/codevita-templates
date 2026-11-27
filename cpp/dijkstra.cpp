// dijkstra.cpp — O((V+E) log V) Dijkstra with long long weights,
// overflow-safe INF, and optional parent tracking for path reconstruction.
// Time: O((V+E) log V)  Space: O(V+E)

#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

// Adjacency list edge: {neighbor, weight}
using Edge = std::pair<int, long long>;
using Graph = std::vector<std::vector<Edge>>;

static const long long INF = 4e18; // safely below LLONG_MAX to avoid overflow

// Run Dijkstra from source `src` on graph with `n` vertices (0-indexed).
// Returns dist[] where dist[v] = min distance from src to v, or INF if unreachable.
// If `parent` is provided, fills parent[v] = predecessor for path reconstruction.
std::vector<long long> dijkstra(
    const Graph& g,
    int src,
    int n,
    std::vector<int>* parent = nullptr)
{
    std::vector<long long> dist(n, INF);
    if (parent) {
        parent->assign(n, -1);
    }
    // Min-heap: {distance, vertex}
    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<>> pq;

    dist[src] = 0;
    pq.push({0LL, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // stale entry
        for (auto [v, w] : g[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (parent) (*parent)[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// Reconstruct shortest path from src to dst using parent array.
// Returns the path [src, ..., dst], or empty vector if dst is unreachable.
std::vector<int> dijkstraPath(
    const std::vector<int>& parent,
    int src, int dst)
{
    if (parent[dst] == -1 && dst != src) return {}; // unreachable
    std::vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == src) break;
    }
    std::reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}
