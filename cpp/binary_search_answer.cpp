// binary_search_answer.cpp — Overflow-safe binary search on the answer.
// firstTrue: smallest x in [lo, hi] where pred(x) is true (minimize).
// lastTrue:  largest  x in [lo, hi] where pred(x) is true (maximize).
// Time: O(log(hi-lo) * cost(pred))  Space: O(1)

#include <climits>
#include <functional>
#include <optional>
#include <stdexcept>

// Overflow-safe midpoint for any lo <= hi in [LLONG_MIN, LLONG_MAX].
inline long long safeMid(long long lo, long long hi) {
    unsigned long long ulo = static_cast<unsigned long long>(lo);
    unsigned long long uhi = static_cast<unsigned long long>(hi);
    unsigned long long delta = uhi - ulo;
    return lo + static_cast<long long>(delta / 2ULL);
}

// Find the FIRST (smallest) value x in [lo, hi] for which pred(x) == true.
// Returns std::nullopt if no value in [lo, hi] satisfies pred.
std::optional<long long> firstTrue(
    long long lo, long long hi, const std::function<bool(long long)>& pred)
{
    std::optional<long long> ans;
    while (lo <= hi) {
        long long mid = safeMid(lo, hi);
        if (pred(mid)) {
            ans = mid;
            if (mid == LLONG_MIN) break;
            hi = mid - 1;
        } else {
            if (mid == LLONG_MAX) break;
            lo = mid + 1;
        }
    }
    return ans;
}

// Find the LAST (largest) value x in [lo, hi] for which pred(x) == true.
// Returns std::nullopt if no value in [lo, hi] satisfies pred.
std::optional<long long> lastTrue(
    long long lo, long long hi, const std::function<bool(long long)>& pred)
{
    std::optional<long long> ans;
    while (lo <= hi) {
        long long mid = safeMid(lo, hi);
        if (pred(mid)) {
            ans = mid;
            if (mid == LLONG_MAX) break;
            lo = mid + 1;
        } else {
            if (mid == LLONG_MIN) break;
            hi = mid - 1;
        }
    }
    return ans;
}

// Integer square root via binary search covering full [0, LLONG_MAX] range.
// Throws std::invalid_argument if x < 0.
long long isqrt(long long x) {
    if (x < 0) {
        throw std::invalid_argument("isqrt input must be non-negative");
    }
    // 3037000499^2 <= LLONG_MAX < 3037000500^2
    auto res = lastTrue(0LL, 3037000499LL, [x](long long m) { return m * m <= x; });
    return res.value_or(0LL);
}
