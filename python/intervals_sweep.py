# intervals_sweep.py — Interval merger and sweep-line maximum overlap counter.
# Handles exact boundary ties correctly with event-based sweep line.
# Time: O(N log N)  Space: O(N)

from typing import List, Tuple


def merge_intervals(
    intervals: List[Tuple[int, int]]
) -> List[Tuple[int, int]]:
    """Merge overlapping or touching intervals.

    Args:
        intervals: list of (start, end) inclusive pairs.

    Returns:
        Sorted list of merged non-overlapping intervals.
        Example: [(1,3),(2,6),(8,10)] -> [(1,6),(8,10)]
    """
    if not intervals:
        return []
    intervals = sorted(intervals)
    merged: List[Tuple[int, int]] = [intervals[0]]

    for start, end in intervals[1:]:
        if start <= merged[-1][1] + 1:  # overlapping or touching
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))

    return merged


def max_concurrent_overlap(
    intervals: List[Tuple[int, int]]
) -> Tuple[int, int]:
    """Find the maximum number of intervals overlapping at any single point.

    Uses coordinate compression via sweep-line events.
    For inclusive [start, end] intervals: +1 at start, -1 at end+1.

    Args:
        intervals: list of (start, end) inclusive pairs.

    Returns:
        (max_overlap, peak_point): maximum simultaneous count and where it occurs.
    """
    if not intervals:
        return 0, 0

    events: List[Tuple[int, int]] = []
    for start, end in intervals:
        events.append((start, +1))
        events.append((end + 1, -1))

    events.sort()

    cur = 0
    max_overlap = 0
    peak_point = events[0][0]

    for pos, delta in events:
        cur += delta
        if cur > max_overlap:
            max_overlap = cur
            peak_point = pos

    return max_overlap, peak_point


def count_overlap_at(
    intervals: List[Tuple[int, int]], point: int
) -> int:
    """Count how many intervals contain `point` (inclusive endpoints)."""
    return sum(1 for s, e in intervals if s <= point <= e)
