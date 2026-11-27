# number_theory.py — Modular inverse, Sieve of Eratosthenes, and nCr % MOD.
# All functions validate inputs and handle edge cases cleanly.
# Time: mod_pow O(log e), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

import math


def mod_pow(base: int, exp: int, mod: int) -> int:
    """Compute (base^exp) % mod using fast exponentiation.

    Raises ValueError if mod <= 0 or exp < 0.
    """
    if mod <= 0:
        raise ValueError("Modulus must be positive")
    if exp < 0:
        raise ValueError("Exponent must be non-negative")
    return pow(base, exp, mod)


def mod_inv(a: int, mod: int) -> int:
    """Modular multiplicative inverse of a modulo a prime mod.

    Raises ValueError if mod <= 1 or gcd(a, mod) != 1.
    """
    if mod <= 1:
        raise ValueError("Modulus must be greater than 1")
    if math.gcd(a, mod) != 1:
        raise ValueError(f"Modular inverse of {a} mod {mod} does not exist")
    return pow(a, mod - 2, mod)


def mod_inv_extended(a: int, mod: int) -> int:
    """Modular inverse using extended Euclidean algorithm (works for non-prime mod)."""
    if mod <= 1:
        raise ValueError("Modulus must be greater than 1")
    g, x, _ = _extended_gcd(a % mod, mod)
    if g != 1:
        raise ValueError(f"Inverse of {a} mod {mod} does not exist (gcd={g})")
    return x % mod


def _extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    if a == 0:
        return b, 0, 1
    g, x, y = _extended_gcd(b % a, a)
    return g, y - (b // a) * x, x


def sieve(n: int) -> list[bool]:
    """Sieve of Eratosthenes: returns is_prime list of size n+1."""
    if n < 0:
        return []
    is_prime: list[bool] = [True] * (n + 1)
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


def primes_up_to(n: int) -> list[int]:
    """Return all primes up to n using the sieve."""
    return [i for i, p in enumerate(sieve(n)) if p]


class Combinatorics:
    """Precomputed factorials for fast nCr % MOD queries.

    Requires prime mod > 1 and 0 <= max_n < mod.
    """

    def __init__(self, max_n: int, mod: int) -> None:
        if mod <= 1:
            raise ValueError("Modulus must be greater than 1")
        if max_n < 0 or max_n >= mod:
            raise ValueError("Must satisfy 0 <= max_n < mod")
        self.max_n: int = max_n
        self.MOD: int = mod
        self.fact: list[int] = [1] * (max_n + 1)
        self.inv_fact: list[int] = [1] * (max_n + 1)

        for i in range(1, max_n + 1):
            self.fact[i] = self.fact[i - 1] * i % mod

        self.inv_fact[max_n] = mod_inv(self.fact[max_n], mod)
        for i in range(max_n - 1, -1, -1):
            self.inv_fact[i] = self.inv_fact[i + 1] * (i + 1) % mod

    def ncr(self, n: int, r: int) -> int:
        """Return C(n, r) % MOD. Returns 0 if r < 0 or r > n. Raises if n > max_n."""
        if n < 0 or n > self.max_n:
            raise ValueError(f"n={n} out of range [0, {self.max_n}]")
        if r < 0 or r > n:
            return 0
        return self.fact[n] * self.inv_fact[r] % self.MOD * self.inv_fact[n - r] % self.MOD

    def npr(self, n: int, r: int) -> int:
        """Return P(n, r) = n!/(n-r)! % MOD. Returns 0 if r < 0 or r > n."""
        if n < 0 or n > self.max_n:
            raise ValueError(f"n={n} out of range [0, {self.max_n}]")
        if r < 0 or r > n:
            return 0
        return self.fact[n] * self.inv_fact[n - r] % self.MOD
