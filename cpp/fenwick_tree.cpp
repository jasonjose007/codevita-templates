// fenwick_tree.cpp — 1-indexed Fenwick Tree (Binary Indexed Tree) supporting
// point updates and prefix/range sum queries in O(log N).
// Time: O(N) build, O(log N) update/query  Space: O(N)

#include <stdexcept>
#include <vector>

struct FenwickTree {
    int n;
    std::vector<long long> tree;

    // Initialize BIT for n elements (1-indexed: positions 1..n).
    explicit FenwickTree(int n) : n(n) {
        if (n < 0) {
            throw std::invalid_argument("FenwickTree size must be non-negative");
        }
        tree.assign(n + 1, 0LL);
    }

    // Build from an existing array arr[0..n-1] (0-indexed input) in O(N).
    explicit FenwickTree(const std::vector<long long>& arr)
        : n(static_cast<int>(arr.size())), tree(arr.size() + 1, 0LL) {
        for (int i = 1; i <= n; ++i) {
            tree[i] += arr[i - 1];
            int j = i + (i & -i);
            if (j <= n) {
                tree[j] += tree[i];
            }
        }
    }

    // Add `delta` to position i (1-indexed). Ignores out-of-range indices safely.
    void update(int i, long long delta) {
        if (i < 1 || i > n) return;
        for (; i <= n; i += i & -i) {
            tree[i] += delta;
        }
    }

    // Returns prefix sum of elements at positions [1..i] (1-indexed).
    long long query(int i) const {
        if (i < 1) return 0;
        if (i > n) i = n;
        long long s = 0;
        for (; i > 0; i -= i & -i) {
            s += tree[i];
        }
        return s;
    }

    // Alias for query(i): returns prefix sum [1..i].
    long long prefix(int i) const {
        return query(i);
    }

    // Returns range sum: sum of elements at positions [l..r] (1-indexed, inclusive).
    long long query(int l, int r) const {
        if (l > r || r < 1 || l > n) return 0;
        if (l < 1) l = 1;
        if (r > n) r = n;
        return query(r) - query(l - 1);
    }
};
