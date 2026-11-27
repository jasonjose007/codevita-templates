// number_theory.cpp — Overflow-safe modPow, modInv (prime mod), Sieve of
// Eratosthenes, and precomputed nCr % MOD using factorials.
// Time: modPow O(log e), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

#include <stdexcept>
#include <vector>

// Overflow-safe modular multiplication (a * b) % mod for 64-bit integers.
inline long long mulMod(long long a, long long b, long long mod) {
    a %= mod;
    if (a < 0) a += mod;
    b %= mod;
    if (b < 0) b += mod;
#ifdef __SIZEOF_INT128__
    __extension__ typedef __int128 int128_t;
    return static_cast<long long>((static_cast<int128_t>(a) * b) % mod);
#else
    long long res = 0;
    while (b > 0) {
        if (b & 1) {
            res = (res >= mod - a) ? (res - (mod - a)) : (res + a);
        }
        a = (a >= mod - a) ? (a - (mod - a)) : (a + a);
        b >>= 1;
    }
    return res;
#endif
}

// Iterative binary exponentiation: computes (base^exp) % mod.
// Validates mod > 1 and exp >= 0.
long long modPow(long long base, long long exp, long long mod) {
    if (mod <= 1) {
        throw std::invalid_argument("Modulus must be greater than 1");
    }
    if (exp < 0) {
        throw std::invalid_argument("Exponent must be non-negative");
    }
    long long result = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = mulMod(result, base, mod);
        base = mulMod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

// Modular multiplicative inverse using Fermat's little theorem.
// Requires mod > 1 to be prime and a not divisible by mod.
long long modInv(long long a, long long mod) {
    if (mod <= 1) {
        throw std::invalid_argument("Modulus must be greater than 1");
    }
    long long norm = a % mod;
    if (norm < 0) norm += mod;
    if (norm == 0) {
        throw std::invalid_argument("Modular inverse does not exist for 0");
    }
    return modPow(norm, mod - 2, mod);
}

// Sieve of Eratosthenes: returns bool vector isPrime of size maxN+1.
std::vector<bool> sieve(int maxN) {
    if (maxN < 0) return {};
    std::vector<bool> isPrime(static_cast<size_t>(maxN) + 1, true);
    isPrime[0] = false;
    if (maxN >= 1) isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= maxN; ++i) {
        if (isPrime[i]) {
            for (long long j = 1LL * i * i; j <= maxN; j += i) {
                isPrime[static_cast<size_t>(j)] = false;
            }
        }
    }
    return isPrime;
}

// Returns all primes up to maxN using the sieve.
std::vector<int> primes(int maxN) {
    auto isPrime = sieve(maxN);
    std::vector<int> ps;
    for (int i = 2; i <= maxN; ++i) {
        if (isPrime[i]) ps.push_back(i);
    }
    return ps;
}

// Precompute factorials and inverse factorials for nCr % MOD queries.
// Requires prime MOD > 1 and 0 <= maxN < MOD.
struct Combinatorics {
    int maxN;
    long long MOD;
    std::vector<long long> fact, inv_fact;

    Combinatorics(int maxN, long long mod)
        : maxN(maxN), MOD(mod), fact(maxN >= 0 ? static_cast<size_t>(maxN) + 1 : 0),
          inv_fact(maxN >= 0 ? static_cast<size_t>(maxN) + 1 : 0) {
        if (mod <= 1) {
            throw std::invalid_argument("Modulus must be greater than 1");
        }
        if (maxN < 0 || maxN >= mod) {
            throw std::invalid_argument("Must satisfy 0 <= maxN < mod");
        }
        fact[0] = 1;
        for (int i = 1; i <= maxN; ++i) {
            fact[i] = mulMod(fact[i - 1], i, MOD);
        }
        inv_fact[maxN] = modInv(fact[maxN], MOD);
        for (int i = maxN - 1; i >= 0; --i) {
            inv_fact[i] = mulMod(inv_fact[i + 1], i + 1, MOD);
        }
    }

    // Returns C(n, r) % MOD. Returns 0 if r < 0 or r > n. Throws if n < 0 or n > maxN.
    long long nCr(int n, int r) const {
        if (n < 0 || n > maxN) {
            throw std::out_of_range("n must satisfy 0 <= n <= maxN");
        }
        if (r < 0 || r > n) return 0;
        return mulMod(fact[n], mulMod(inv_fact[r], inv_fact[n - r], MOD), MOD);
    }
};
