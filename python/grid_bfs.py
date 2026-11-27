# grid_bfs.py — Single-source and multi-source 4-dir / 8-dir 2D grid BFS
# using collections.deque. Supports path reconstruction.
# Time: O(R*C)  Space: O(R*C)

from collections import deque
from typing import List, Tuple, Optional, Dict

# 4-directional moves: up, down, left, right
DIRS4 = [(-1, 0), (1, 0), (0, -1), (0, 1)]

# 8-directional moves (adds 4 diagonals)
DIRS8 = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]


def in_bounds(r: int, c: int, rows: int, cols: int) -> bool:
    return 0 <= r < rows and 0 <= c < cols


def grid_bfs(
    grid: List[List[int]],
    sr: int, sc: int,
    dirs: list = DIRS4,
    blocked_val: int = 1,
) -> Tuple[List[List[int]], Dict[Tuple[int,int], Optional[Tuple[int,int]]]]:
    """Single-source BFS on a 2D grid.

    Args:
        grid: 2D grid where blocked_val means impassable.
        sr, sc: source row and column.
        dirs: DIRS4 or DIRS8 for 4- or 8-directional movement.
        blocked_val: cell value that blocks movement.

    Returns:
        (dist, parent):
            dist[r][c] = minimum steps from (sr,sc), or -1 if unreachable.
            parent[(r,c)] = predecessor cell, or None for the source.
    """
    rows, cols = len(grid), len(grid[0])
    dist: List[List[int]] = [[-1]*cols for _ in range(rows)]
    parent: Dict[Tuple[int,int], Optional[Tuple[int,int]]] = {}

    if grid[sr][sc] == blocked_val:
        return dist, parent

    dist[sr][sc] = 0
    parent[(sr, sc)] = None
    q: deque = deque()
    q.append((sr, sc))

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
    grid: List[List[int]],
    sources: List[Tuple[int,int]],
    dirs: list = DIRS4,
    blocked_val: int = 1,
) -> List[List[int]]:
    """Multi-source BFS: seeds all sources at distance 0 simultaneously.

    Args:
        grid: 2D grid.
        sources: list of (row, col) starting points (must be walkable).
        dirs: DIRS4 or DIRS8.
        blocked_val: impassable cell value.

    Returns:
        dist[r][c] = distance to nearest source, or -1 if unreachable.
    """
    rows, cols = len(grid), len(grid[0])
    dist: List[List[int]] = [[-1]*cols for _ in range(rows)]
    q: deque = deque()

    for sr, sc in sources:
        if in_bounds(sr, sc, rows, cols) and grid[sr][sc] != blocked_val and dist[sr][sc] == -1:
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
    parent: Dict[Tuple[int,int], Optional[Tuple[int,int]]],
    er: int, ec: int
) -> List[Tuple[int,int]]:
    """Reconstruct path from BFS source to (er, ec) using parent dict.

    Returns list of cells from source to target, or [] if unreachable.
    """
    if (er, ec) not in parent:
        return []
    path = []
    cur: Optional[Tuple[int,int]] = (er, ec)
    while cur is not None:
        path.append(cur)
        cur = parent[cur]
    path.reverse()
    return path
