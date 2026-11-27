// number_theory.cpp — Iterative modPow, modInv (prime mod), Sieve of
// Eratosthenes, and precomputed nCr % MOD using factorials.
// Time: modPow O(log e), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

#include <vector>
#include <stdexcept>

// Iterative binary exponentiation: computes (base^exp) % mod.
// Handles exp == 0 correctly; mod must be > 1.
long long modPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Modular multiplicative inverse using Fermat's little theorem.
// Requires mod to be a prime and a not divisible by mod.
long long modInv(long long a, long long mod) {
    return modPow(a, mod - 2, mod);
}

// Sieve of Eratosthenes: returns bool vector isPrime of size n+1.
// isPrime[i] == true iff i is prime; handles n == 0, 1 correctly.
std::vector<bool> sieve(int n) {
    if (n < 0) return {};
    std::vector<bool> isPrime(n + 1, true);
    isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i)
                isPrime[j] = false;
        }
    }
    return isPrime;
}

// Returns all primes up to n using the sieve.
std::vector<int> primes(int n) {
    auto isPrime = sieve(n);
    std::vector<int> ps;
    for (int i = 2; i <= n; i++)
        if (isPrime[i]) ps.push_back(i);
    return ps;
}

// Precompute factorials and inverse factorials for nCr % MOD queries.
// MOD should be a prime. maxN = maximum value of n in nCr(n, r).
struct Combinatorics {
    long long MOD;
    std::vector<long long> fact, inv_fact;

    Combinatorics(int maxN, long long mod) : MOD(mod), fact(maxN + 1), inv_fact(maxN + 1) {
        fact[0] = 1;
        for (int i = 1; i <= maxN; i++) fact[i] = fact[i-1] * i % MOD;
        inv_fact[maxN] = modPow(fact[maxN], MOD - 2, MOD);
        for (int i = maxN - 1; i >= 0; i--) inv_fact[i] = inv_fact[i+1] * (i+1) % MOD;
    }

    // Returns C(n, r) % MOD. Returns 0 if r < 0 or r > n.
    long long nCr(int n, int r) const {
        if (r < 0 || r > n) return 0;
        return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n-r] % MOD;
    }
};
