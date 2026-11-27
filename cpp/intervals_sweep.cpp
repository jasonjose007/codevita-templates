// intervals_sweep.cpp — Overlapping interval merger and sweep-line maximum
// concurrent overlap counter (overflow-safe for LLONG_MAX bounds).
// Time: O(N log N)  Space: O(N)

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <utility>
#include <vector>

// Merge overlapping or adjacent integer intervals [start, end] (inclusive).
// Throws std::invalid_argument if any interval has start > end.
std::vector<std::pair<long long, long long>> mergeIntervals(
    std::vector<std::pair<long long, long long>> intervals)
{
    for (const auto& [l, r] : intervals) {
        if (l > r) {
            throw std::invalid_argument("Invalid interval: start > end");
        }
    }
    if (intervals.empty()) return {};
    std::sort(intervals.begin(), intervals.end());

    std::vector<std::pair<long long, long long>> merged;
    merged.push_back(intervals[0]);
    for (size_t i = 1; i < intervals.size(); ++i) {
        long long curEnd = merged.back().second;
        if (intervals[i].first <= curEnd ||
            (curEnd != LLONG_MAX && intervals[i].first == curEnd + 1)) {
            merged.back().second = std::max(curEnd, intervals[i].second);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

// Sweep-line: count maximum number of closed intervals [start, end] overlapping at any point.
// Uses {pos, 0} for start and {pos, 1} for end so starts sort before ends at ties.
// Returns {maxOverlap, peakPoint}. Throws std::invalid_argument if start > end.
std::pair<int, long long> maxConcurrentOverlap(
    const std::vector<std::pair<long long, long long>>& intervals)
{
    for (const auto& [l, r] : intervals) {
        if (l > r) {
            throw std::invalid_argument("Invalid interval: start > end");
        }
    }
    if (intervals.empty()) return {0, 0};

    // Event: {coordinate, type} where 0 = start, 1 = end
    std::vector<std::pair<long long, int>> events;
    events.reserve(intervals.size() * 2);
    for (const auto& [l, r] : intervals) {
        events.push_back({l, 0});
        events.push_back({r, 1});
    }
    std::sort(events.begin(), events.end());

    int cur = 0;
    int maxCount = 0;
    long long peak = events[0].first;
    for (const auto& [pos, type] : events) {
        if (type == 0) {
            ++cur;
            if (cur > maxCount) {
                maxCount = cur;
                peak = pos;
            }
        } else {
            --cur;
        }
    }
    return {maxCount, peak};
}
