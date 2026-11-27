// dsu.cpp — Disjoint Set Union (Union-Find) with path compression,
// union by size, component count tracking, and connected(a, b) query.
// Time: O(α(N)) per operation (near-constant)  Space: O(N)

#include <vector>
#include <numeric>

struct DSU {
    std::vector<int> parent, sz;
    int components; // number of distinct components

    // Initialize with n elements (0-indexed).
    explicit DSU(int n) : parent(n), sz(n, 1), components(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    // Find root of x with path compression (iterative).
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path halving
            x = parent[x];
        }
        return x;
    }

    // Union sets containing a and b. Returns false if already same set.
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        --components;
        return true;
    }

    // Returns true if a and b are in the same component.
    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    // Returns the size of the component containing x.
    int size(int x) {
        return sz[find(x)];
    }
};
