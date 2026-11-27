// dsu.cpp — Disjoint Set Union (Union-Find) with path compression,
// union by size, component count tracking, and bounds-checked operations.
// Time: O(α(N)) per operation (near-constant)  Space: O(N)

#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

struct DSU {
    int n;
    std::vector<int> parent, sz;
    int components;

    // Initialize with n elements (0-indexed). Throws std::invalid_argument if n < 0.
    explicit DSU(int n) : n(n), components(n) {
        if (n < 0) {
            throw std::invalid_argument("DSU size must be non-negative");
        }
        parent.resize(n);
        sz.assign(n, 1);
        std::iota(parent.begin(), parent.end(), 0);
    }

    // Find root of x with iterative path halving.
    int find(int x) {
        if (x < 0 || x >= n) {
            throw std::out_of_range("DSU element index out of range");
        }
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    // Union sets containing a and b. Returns false if already in the same set.
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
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
