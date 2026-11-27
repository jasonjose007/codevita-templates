// binary_search_answer.cpp — Overflow-safe binary search on the answer.
// firstTrue: smallest x in [lo,hi] where pred(x) is true (minimize).
// lastTrue:  largest  x in [lo,hi] where pred(x) is true (maximize).
// Time: O(log(hi-lo) * cost(pred))  Space: O(1)

#include <functional>

// Find the FIRST (smallest) value x in [lo, hi] for which pred(x) == true.
// Assumes pred is monotone: false...false, true...true.
// Returns hi+1 if pred is false for all values (no valid answer).
long long firstTrue(long long lo, long long hi, std::function<bool(long long)> pred) {
    long long ans = hi + 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

// Find the LAST (largest) value x in [lo, hi] for which pred(x) == true.
// Assumes pred is monotone: true...true, false...false.
// Returns lo-1 if pred is false for all values (no valid answer).
long long lastTrue(long long lo, long long hi, std::function<bool(long long)> pred) {
    long long ans = lo - 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

// Integer square root via binary search (safe alternative to sqrt for long long).
// Returns largest x such that x*x <= n.
long long isqrt(long long n) {
    if (n < 0) return -1;
    return lastTrue(0, (long long)2e9, [n](long long x) { return x * x <= n; });
}
