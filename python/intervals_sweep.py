# intervals_sweep.py — Interval merger and sweep-line maximum overlap counter.
# Validates start <= end and handles exact boundary ties cleanly.
# Time: O(N log N)  Space: O(N)


def _validate_intervals(intervals: list[tuple[int, int]]) -> None:
    for start, end in intervals:
        if start > end:
            raise ValueError(f"Invalid interval ({start}, {end}): start > end")


def merge_intervals(
    intervals: list[tuple[int, int]],
) -> list[tuple[int, int]]:
    """Merge overlapping or touching intervals [start, end] (inclusive)."""
    _validate_intervals(intervals)
    if not intervals:
        return []
    intervals = sorted(intervals)
    merged: list[tuple[int, int]] = [intervals[0]]

    for start, end in intervals[1:]:
        if start <= merged[-1][1] + 1:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))

    return merged


def max_concurrent_overlap(
    intervals: list[tuple[int, int]],
) -> tuple[int, int]:
    """Find the maximum number of closed intervals overlapping at any single point.

    Uses {pos, 0} for start and {pos, 1} for end so starts precede ends at ties.
    Returns (max_overlap, peak_point).
    """
    _validate_intervals(intervals)
    if not intervals:
        return 0, 0

    events: list[tuple[int, int]] = []
    for start, end in intervals:
        events.append((start, 0))
        events.append((end, 1))

    events.sort()

    cur = 0
    max_overlap = 0
    peak_point = events[0][0]

    for pos, kind in events:
        if kind == 0:
            cur += 1
            if cur > max_overlap:
                max_overlap = cur
                peak_point = pos
        else:
            cur -= 1

    return max_overlap, peak_point


def count_overlap_at(
    intervals: list[tuple[int, int]], point: int
) -> int:
    """Count how many intervals contain `point` (inclusive endpoints)."""
    _validate_intervals(intervals)
    return sum(1 for s, e in intervals if s <= point <= e)
