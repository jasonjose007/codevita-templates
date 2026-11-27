# dsu.py — Path-compressed Disjoint Set Union (Union-Find) class
# with union by size, component count, and bounds-checked operations.
# Time: O(α(N)) per operation (near-constant)  Space: O(N)


class DSU:
    """Disjoint Set Union (Union-Find) with path compression + union by size."""

    def __init__(self, n: int) -> None:
        """Initialize with n elements labeled 0..n-1. Raises ValueError if n < 0."""
        if n < 0:
            raise ValueError("DSU size must be non-negative")
        self.n: int = n
        self.parent: list[int] = list(range(n))
        self.size: list[int] = [1] * n
        self.components: int = n

    def find(self, x: int) -> int:
        """Find root of x with iterative path halving."""
        if not (0 <= x < self.n):
            raise IndexError(f"DSU index {x} out of range [0, {self.n})")
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        """Unite the sets containing a and b. Returns True if merged."""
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
