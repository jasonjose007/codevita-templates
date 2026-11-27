# dijkstra.py — heapq-based Dijkstra's shortest path algorithm with
# input validation and path reconstruction.
# Time: O((V+E) log V)  Space: O(V+E)

import heapq

INF = float('inf')


def dijkstra(
    graph: list[list[tuple[int, int]]],
    src: int,
    n: int,
) -> tuple[list[float], list[int]]:
    """Dijkstra's algorithm from source `src` on `n`-vertex graph (0-indexed).

    Raises ValueError on invalid n, graph size, vertex bounds, or negative weights.
    """
    if n <= 0 or len(graph) != n:
        raise ValueError("Invalid vertex count or graph length")
    if not (0 <= src < n):
        raise ValueError(f"Source vertex {src} out of range [0, {n})")

    for u in range(n):
        for v, w in graph[u]:
            if not (0 <= v < n):
                raise ValueError(f"Neighbor vertex {v} out of range [0, {n})")
            if w < 0:
                raise ValueError(f"Negative edge weight {w} not allowed in Dijkstra")

    dist: list[float] = [INF] * n
    parent: list[int] = [-1] * n
    dist[src] = 0

    heap: list[tuple[float, int]] = [(0, src)]
    while heap:
        d, u = heapq.heappop(heap)
        if d > dist[u]:
            continue
        for v, w in graph[u]:
            nd = dist[u] + w
            if nd < dist[v]:
                dist[v] = nd
                parent[v] = u
                heapq.heappush(heap, (nd, v))

    return dist, parent


def reconstruct_path(parent: list[int], src: int, dst: int) -> list[int]:
    """Reconstruct shortest path from src to dst using parent array.

    Raises ValueError if src or dst is out of range. Returns [] if unreachable.
    """
    n = len(parent)
    if not (0 <= src < n) or not (0 <= dst < n):
        raise ValueError("Source or destination vertex out of range")
    if parent[dst] == -1 and dst != src:
        return []
    path: list[int] = []
    v = dst
    while v != -1:
        path.append(v)
        if v == src:
            break
        v = parent[v]
    if not path or path[-1] != src:
        return []
    path.reverse()
    return path


def dijkstra_dict(
    graph: dict[int, list[tuple[int, int]]],
    src: int,
) -> tuple[dict[int, float], dict[int, int]]:
    """Dijkstra on a dict-based graph (for sparse / non-contiguous vertex IDs)."""
    for adj in graph.values():
        for _, w in adj:
            if w < 0:
                raise ValueError(f"Negative edge weight {w} not allowed in Dijkstra")

    dist: dict[int, float] = {src: 0}
    parent: dict[int, int] = {}
    heap: list[tuple[float, int]] = [(0, src)]

    while heap:
        d, u = heapq.heappop(heap)
        if d > dist.get(u, INF):
            continue
        for v, w in graph.get(u, []):
            nd = d + w
            if nd < dist.get(v, INF):
                dist[v] = nd
                parent[v] = u
                heapq.heappush(heap, (nd, v))

    return dist, parent
