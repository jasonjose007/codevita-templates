# number_theory.py — Modular inverse, Sieve of Eratosthenes, and nCr % MOD.
# All functions are contest-ready with edge-case handling.
# Time: mod_pow O(log e), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

from typing import List


def mod_pow(base: int, exp: int, mod: int) -> int:
    """Compute (base^exp) % mod using fast exponentiation.

    Handles exp == 0, base == 0, negative base (via Python's % semantics).
    """
    return pow(base, exp, mod)  # Python built-in is already iterative & optimal


def mod_inv(a: int, mod: int) -> int:
    """Modular multiplicative inverse of a modulo a prime mod.

    Uses Fermat's little theorem: a^(mod-2) % mod.
    Requires mod to be prime and gcd(a, mod) == 1.
    """
    return pow(a, mod - 2, mod)


def mod_inv_extended(a: int, mod: int) -> int:
    """Modular inverse using extended Euclidean algorithm (works for non-prime mod).

    Returns x such that a*x ≡ 1 (mod m). Raises ValueError if inverse doesn't exist.
    """
    g, x, _ = _extended_gcd(a % mod, mod)
    if g != 1:
        raise ValueError(f"Inverse of {a} mod {mod} does not exist (gcd={g})")
    return x % mod


def _extended_gcd(a: int, b: int):
    if a == 0:
        return b, 0, 1
    g, x, y = _extended_gcd(b % a, a)
    return g, y - (b // a) * x, x


def sieve(n: int) -> List[bool]:
    """Sieve of Eratosthenes: returns is_prime list of size n+1.

    is_prime[i] is True iff i is prime. Handles n < 2 correctly.
    """
    if n < 0:
        return []
    is_prime = [True] * (n + 1)
    is_prime[0] = False
    if n >= 1:
        is_prime[1] = False
    i = 2
    while i * i <= n:
        if is_prime[i]:
            for j in range(i * i, n + 1, i):
                is_prime[j] = False
        i += 1
    return is_prime


def primes_up_to(n: int) -> List[int]:
    """Return all primes up to n using the sieve."""
    return [i for i, p in enumerate(sieve(n)) if p]


class Combinatorics:
    """Precomputed factorials for fast nCr % MOD queries.

    MOD should be a prime. Initialize with max_n = largest n in nCr(n, r).
    """

    def __init__(self, max_n: int, mod: int) -> None:
        self.MOD = mod
        self.fact: List[int] = [1] * (max_n + 1)
        self.inv_fact: List[int] = [1] * (max_n + 1)

        for i in range(1, max_n + 1):
            self.fact[i] = self.fact[i - 1] * i % mod

        self.inv_fact[max_n] = mod_inv(self.fact[max_n], mod)
        for i in range(max_n - 1, -1, -1):
            self.inv_fact[i] = self.inv_fact[i + 1] * (i + 1) % mod

    def ncr(self, n: int, r: int) -> int:
        """Return C(n, r) % MOD. Returns 0 if r < 0 or r > n."""
        if r < 0 or r > n:
            return 0
        return self.fact[n] * self.inv_fact[r] % self.MOD * self.inv_fact[n - r] % self.MOD

    def npr(self, n: int, r: int) -> int:
        """Return P(n, r) = n!/(n-r)! % MOD. Returns 0 if r < 0 or r > n."""
        if r < 0 or r > n:
            return 0
        return self.fact[n] * self.inv_fact[n - r] % self.MOD
