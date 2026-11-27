# grid_bfs.py — Single-source and multi-source 4-dir / 8-dir 2D grid BFS
# using collections.deque. Supports path reconstruction and empty/ragged checks.
# Time: O(R*C)  Space: O(R*C)

from collections import deque
from typing import Optional

# 4-directional moves: up, down, left, right
DIRS4: list[tuple[int, int]] = [(-1, 0), (1, 0), (0, -1), (0, 1)]

# 8-directional moves (adds 4 diagonals)
DIRS8: list[tuple[int, int]] = [
    (-1, -1), (-1, 0), (-1, 1),
    (0, -1),           (0, 1),
    (1, -1),  (1, 0),  (1, 1),
]


def in_bounds(r: int, c: int, rows: int, cols: int) -> bool:
    return 0 <= r < rows and 0 <= c < cols


def _validate_grid(grid: list[list[int]]) -> tuple[int, int]:
    rows = len(grid)
    cols = len(grid[0]) if rows > 0 else 0
    for row in grid:
        if len(row) != cols:
            raise ValueError("Grid must be rectangular")
    return rows, cols


def grid_bfs(
    grid: list[list[int]],
    sr: int,
    sc: int,
    dirs: list[tuple[int, int]] = DIRS4,
    blocked_val: int = 1,
) -> tuple[list[list[int]], dict[tuple[int, int], Optional[tuple[int, int]]]]:
    """Single-source BFS on a 2D grid.

    Returns (dist, parent). Returns ([], {}) for empty grids.
    Raises ValueError if grid is ragged or (sr, sc) is out of bounds.
    """
    rows, cols = _validate_grid(grid)
    if rows == 0 or cols == 0:
        return [], {}
    if not in_bounds(sr, sc, rows, cols):
        raise ValueError(f"Source ({sr}, {sc}) out of bounds for {rows}x{cols} grid")

    dist: list[list[int]] = [[-1] * cols for _ in range(rows)]
    parent: dict[tuple[int, int], Optional[tuple[int, int]]] = {}

    if grid[sr][sc] == blocked_val:
        return dist, parent

    dist[sr][sc] = 0
    parent[(sr, sc)] = None
    q: deque[tuple[int, int]] = deque([(sr, sc)])

    while q:
        r, c = q.popleft()
        for dr, dc in dirs:
            nr, nc = r + dr, c + dc
            if in_bounds(nr, nc, rows, cols) and grid[nr][nc] != blocked_val and dist[nr][nc] == -1:
                dist[nr][nc] = dist[r][c] + 1
                parent[(nr, nc)] = (r, c)
                q.append((nr, nc))

    return dist, parent


def multi_source_bfs(
    grid: list[list[int]],
    sources: list[tuple[int, int]],
    dirs: list[tuple[int, int]] = DIRS4,
    blocked_val: int = 1,
) -> list[list[int]]:
    """Multi-source BFS: seeds all sources at distance 0 simultaneously.

    Returns [] for empty grids. Raises ValueError if grid is ragged or any
    source coordinate is out of bounds.
    """
    rows, cols = _validate_grid(grid)
    if rows == 0 or cols == 0:
        return []

    dist: list[list[int]] = [[-1] * cols for _ in range(rows)]
    q: deque[tuple[int, int]] = deque()

    for sr, sc in sources:
        if not in_bounds(sr, sc, rows, cols):
            raise ValueError(f"Source ({sr}, {sc}) out of bounds for {rows}x{cols} grid")
        if grid[sr][sc] != blocked_val and dist[sr][sc] == -1:
            dist[sr][sc] = 0
            q.append((sr, sc))

    while q:
        r, c = q.popleft()
        for dr, dc in dirs:
            nr, nc = r + dr, c + dc
            if in_bounds(nr, nc, rows, cols) and grid[nr][nc] != blocked_val and dist[nr][nc] == -1:
                dist[nr][nc] = dist[r][c] + 1
                q.append((nr, nc))

    return dist


def reconstruct_path(
    parent: dict[tuple[int, int], Optional[tuple[int, int]]],
    er: int,
    ec: int,
    rows: Optional[int] = None,
    cols: Optional[int] = None,
) -> list[tuple[int, int]]:
    """Reconstruct path from BFS source to (er, ec) using parent dict.

    Validates target bounds if rows and cols are provided.
    Returns [] if target is unreachable.
    """
    if rows is not None and cols is not None and not in_bounds(er, ec, rows, cols):
        raise ValueError(f"Target ({er}, {ec}) out of bounds for {rows}x{cols} grid")
    if (er, ec) not in parent:
        return []
    path: list[tuple[int, int]] = []
    cur: Optional[tuple[int, int]] = (er, ec)
    while cur is not None:
        path.append(cur)
        cur = parent[cur]
    path.reverse()
    return path
