// fenwick_tree.cpp — 1-indexed Fenwick Tree (Binary Indexed Tree) supporting
// point updates and prefix/range sum queries in O(log N).
// Time: O(log N) per update/query  Space: O(N)

#include <vector>

struct FenwickTree {
    int n;
    std::vector<long long> tree;

    // Initialize BIT for n elements (1-indexed: positions 1..n).
    // All values start at 0.
    explicit FenwickTree(int n) : n(n), tree(n + 1, 0LL) {}

    // Build from an existing array a[0..n-1] (0-indexed input) in O(N).
    FenwickTree(const std::vector<long long>& a) : n((int)a.size()), tree(a.size() + 1, 0LL) {
        for (int i = 0; i < n; i++) update(i + 1, a[i]);
    }

    // Add `delta` to position i (1-indexed).
    void update(int i, long long delta) {
        for (; i <= n; i += i & -i)
            tree[i] += delta;
    }

    // Returns prefix sum: sum of elements at positions [1..i] (1-indexed).
    long long prefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i)
            s += tree[i];
        return s;
    }

    // Returns range sum: sum of elements at positions [l..r] (1-indexed, inclusive).
    long long query(int l, int r) const {
        if (l > r) return 0;
        return prefix(r) - prefix(l - 1);
    }

    // Set position i (1-indexed) to value `val`.
    // Requires storing the current values externally to compute delta.
    // Use update(i, val - currentVal) instead if you track values separately.
};
