# dsu.py — Path-compressed Disjoint Set Union (Union-Find) class
# with union by size, component count, and connected() query.
# Time: O(α(N)) per operation (near-constant)  Space: O(N)

from typing import List


class DSU:
    """Disjoint Set Union (Union-Find) with path compression + union by size."""

    def __init__(self, n: int) -> None:
        """Initialize with n elements labeled 0..n-1.

        Args:
            n: number of elements.
        """
        self.parent: List[int] = list(range(n))
        self.size: List[int] = [1] * n
        self.components: int = n  # number of distinct components

    def find(self, x: int) -> int:
        """Find root of x with path compression (iterative path halving)."""
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]  # path halving
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        """Unite the sets containing a and b.

        Returns True if they were in different sets (a merge happened).
        """
        ra, rb = self.find(a), self.find(b)
        if ra == rb:
            return False
        if self.size[ra] < self.size[rb]:
            ra, rb = rb, ra
        self.parent[rb] = ra
        self.size[ra] += self.size[rb]
        self.components -= 1
        return True

    def connected(self, a: int, b: int) -> bool:
        """Return True if a and b are in the same component."""
        return self.find(a) == self.find(b)

    def component_size(self, x: int) -> int:
        """Return the size of the component containing x."""
        return self.size[self.find(x)]
