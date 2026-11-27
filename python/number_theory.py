# number_theory.py — Modular inverse (extended-GCD for any mod > 1, plus
# prime-only Fermat helper), Sieve of Eratosthenes, and Combinatorics (nCr % MOD).
# Time: mod_pow/mod_inv O(log M), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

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


def _extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    """Iterative extended Euclidean algorithm: returns (gcd, x, y) with a*x + b*y = gcd."""
    old_r, r = a, b
    old_s, s = 1, 0
    old_t, t = 0, 1
    while r != 0:
        q = old_r // r
        old_r, r = r, old_r - q * r
        old_s, s = s, old_s - q * s
        old_t, t = t, old_t - q * t
    return old_r, old_s, old_t


def mod_inv(a: int, mod: int) -> int:
    """Modular multiplicative inverse of a modulo mod (prime or composite).

    Uses iterative extended Euclidean algorithm; works for any mod > 1 with gcd(a, mod) == 1.
    Raises ValueError if mod <= 1 or inverse does not exist.
    """
    if mod <= 1:
        raise ValueError("Modulus must be greater than 1")
    g, x, _ = _extended_gcd(a % mod, mod)
    if g != 1:
        raise ValueError(f"Inverse of {a} mod {mod} does not exist (gcd={g})")
    return x % mod


def mod_inv_prime(a: int, prime_mod: int) -> int:
    """Modular multiplicative inverse via Fermat's Little Theorem.

    REQUIRES prime_mod to be prime and gcd(a, prime_mod) == 1.
    """
    if prime_mod <= 1:
        raise ValueError("Modulus must be greater than 1")
    if math.gcd(a, prime_mod) != 1:
        raise ValueError(f"Modular inverse of {a} mod {prime_mod} does not exist")
    return pow(a, prime_mod - 2, prime_mod)


def mod_inv_extended(a: int, mod: int) -> int:
    """Alias for mod_inv(a, mod) using extended Euclidean algorithm."""
    return mod_inv(a, mod)


def _is_prime(n: int) -> bool:
    """Deterministic 64-bit Miller-Rabin primality test (and trial division for small n)."""
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n == p:
            return True
        if n % p == 0:
            return False
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 325, 9375, 28178, 450775, 9780504, 1795265022):
        if a % n == 0:
            continue
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = (x * x) % n
            if x == n - 1:
                break
        else:
            return False
    return True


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

    REQUIRES prime mod > 1 and 0 <= max_n < mod. Enforces primality of mod.
    """

    def __init__(self, max_n: int, mod: int) -> None:
        if mod <= 1 or not _is_prime(mod):
            raise ValueError("Combinatorics requires a prime modulus > 1")
        if max_n < 0 or max_n >= mod:
            raise ValueError("Must satisfy 0 <= max_n < mod")
        self.max_n: int = max_n
        self.MOD: int = mod
        self.fact: list[int] = [1] * (max_n + 1)
        self.inv_fact: list[int] = [1] * (max_n + 1)

        for i in range(1, max_n + 1):
            self.fact[i] = self.fact[i - 1] * i % mod

        self.inv_fact[max_n] = mod_inv_prime(self.fact[max_n], mod)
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
