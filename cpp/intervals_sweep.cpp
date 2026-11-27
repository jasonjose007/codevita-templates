// intervals_sweep.cpp — Overlapping interval merger and sweep-line maximum
// concurrent overlap counter (handles exact boundary ties correctly).
// Time: O(N log N)  Space: O(N)

#include <vector>
#include <algorithm>

// Merge overlapping intervals. Input: list of {start, end} (inclusive).
// Returns merged intervals sorted by start, touching intervals are also merged.
// Example: {{1,3},{2,6},{8,10}} -> {{1,6},{8,10}}
std::vector<std::pair<long long, long long>> mergeIntervals(
    std::vector<std::pair<long long, long long>> intervals)
{
    if (intervals.empty()) return {};
    std::sort(intervals.begin(), intervals.end());
    std::vector<std::pair<long long, long long>> merged;
    merged.push_back(intervals[0]);
    for (size_t i = 1; i < intervals.size(); i++) {
        if (intervals[i].first <= merged.back().second + 1) {
            merged.back().second = std::max(merged.back().second, intervals[i].second);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

// Sweep-line: count the maximum number of intervals overlapping at any point.
// Uses events: +1 at start, -1 at end+1 (for inclusive [start,end] intervals).
// If intervals are half-open [start, end), use -1 at end directly.
// Returns {maxOverlap, peakPoint} — the maximum simultaneous count and where it occurs.
std::pair<int, long long> maxConcurrentOverlap(
    const std::vector<std::pair<long long, long long>>& intervals)
{
    if (intervals.empty()) return {0, 0};
    // Events: {position, delta}: +1 for start, -1 after end
    std::vector<std::pair<long long, int>> events;
    events.reserve(intervals.size() * 2);
    for (auto [l, r] : intervals) {
        events.push_back({l,    +1});
        events.push_back({r + 1, -1});
    }
    std::sort(events.begin(), events.end());

    int cur = 0, maxCount = 0;
    long long peak = events[0].first;
    for (auto [pos, delta] : events) {
        cur += delta;
        if (cur > maxCount) {
            maxCount = cur;
            peak = pos;
        }
    }
    return {maxCount, peak};
}
