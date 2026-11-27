// topo_sort.cpp — Kahn's BFS topological sort with cycle detection.
// Returns nodes in topological order, or empty vector if the graph has a cycle.
// Time: O(V+E)  Space: O(V+E)

#include <vector>
#include <queue>

// Kahn's algorithm on a directed graph with n vertices (0-indexed).
// adj[u] = list of vertices v such that edge u->v exists.
// Returns topological order, or {} if a cycle is detected.
std::vector<int> topoSort(const std::vector<std::vector<int>>& adj, int n) {
    std::vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            ++indegree[v];

    std::queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0) q.push(i);

    std::vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indegree[v] == 0) q.push(v);
        }
    }

    // If not all nodes are in the order, a cycle exists.
    if ((int)order.size() != n) return {};
    return order;
}

// Returns true if the directed graph has a cycle (uses topoSort).
bool hasCycle(const std::vector<std::vector<int>>& adj, int n) {
    return topoSort(adj, n).empty();
}
