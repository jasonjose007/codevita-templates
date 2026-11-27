# dijkstra.py — heapq-based Dijkstra's shortest path algorithm with
# path reconstruction. Handles disconnected graphs and unreachable nodes.
# Time: O((V+E) log V)  Space: O(V+E)

import heapq
from typing import List, Tuple, Dict, Optional

# Graph: adjacency list as dict or list of lists of (neighbor, weight) pairs
INF = float('inf')


def dijkstra(
    graph: List[List[Tuple[int, int]]],
    src: int,
    n: int,
) -> Tuple[List[float], List[int]]:
    """Dijkstra's algorithm from source `src` on `n`-vertex graph (0-indexed).

    Args:
        graph: adjacency list; graph[u] = [(v, w), ...] for edge u->v with weight w.
        src: source vertex (0-indexed).
        n: number of vertices.

    Returns:
        (dist, parent):
            dist[v] = minimum distance from src to v, or INF if unreachable.
            parent[v] = predecessor vertex on shortest path, or -1 if none.
    """
    dist: List[float] = [INF] * n
    parent: List[int] = [-1] * n
    dist[src] = 0

    # Min-heap: (distance, vertex)
    heap: List[Tuple[float, int]] = [(0, src)]

    while heap:
        d, u = heapq.heappop(heap)
        if d > dist[u]:
            continue  # stale entry
        for v, w in graph[u]:
            nd = dist[u] + w
            if nd < dist[v]:
                dist[v] = nd
                parent[v] = u
                heapq.heappush(heap, (nd, v))

    return dist, parent


def reconstruct_path(parent: List[int], src: int, dst: int) -> List[int]:
    """Reconstruct shortest path from src to dst using parent array.

    Returns the path [src, ..., dst], or [] if dst is unreachable.
    """
    if parent[dst] == -1 and dst != src:
        return []  # unreachable
    path: List[int] = []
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
    graph: Dict[int, List[Tuple[int, int]]],
    src: int,
) -> Tuple[Dict[int, float], Dict[int, int]]:
    """Dijkstra on a dict-based graph (for sparse / non-contiguous vertex IDs).

    Args:
        graph: {u: [(v, w), ...]} adjacency dict.
        src: source vertex.

    Returns:
        (dist_dict, parent_dict) mapping vertex -> min_distance / predecessor.
    """
    dist: Dict[int, float] = {}
    parent: Dict[int, int] = {}
    dist[src] = 0
    heap: List[Tuple[float, int]] = [(0, src)]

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
