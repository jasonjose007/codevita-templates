// number_theory.cpp — Overflow-safe modPow, extended-GCD modInv (any mod > 1),
// prime-only modInvPrime, Sieve of Eratosthenes, and precomputed nCr % MOD.
// Time: modPow/modInv O(log M), sieve O(N log log N), nCr precompute O(N)  Space: O(N)

#include <stdexcept>
#include <tuple>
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

// Iterative Extended Euclidean Algorithm: returns {gcd(a, b), x, y} with a*x + b*y = gcd.
inline std::tuple<long long, long long, long long> extendedGcd(long long a, long long b) {
    long long oldR = a, r = b;
    long long oldS = 1, s = 0;
    long long oldT = 0, t = 1;
    while (r != 0) {
        long long q = oldR / r;
        long long nextR = oldR - q * r;
        oldR = r;
        r = nextR;
        long long nextS = oldS - q * s;
        oldS = s;
        s = nextS;
        long long nextT = oldT - q * t;
        oldT = t;
        t = nextT;
    }
    return {oldR, oldS, oldT};
}

// Modular multiplicative inverse using Extended Euclidean Algorithm.
// Works for ANY modulus > 1 (prime or composite) when gcd(a, mod) == 1.
// Throws std::invalid_argument if mod <= 1 or inverse does not exist.
long long modInv(long long a, long long mod) {
    if (mod <= 1) {
        throw std::invalid_argument("Modulus must be greater than 1");
    }
    long long norm = a % mod;
    if (norm < 0) norm += mod;
    auto [g, x, _] = extendedGcd(norm, mod);
    (void)_;
    if (g != 1) {
        throw std::invalid_argument("Modular inverse does not exist (gcd != 1)");
    }
    long long inv = x % mod;
    if (inv < 0) inv += mod;
    return inv;
}

// Modular multiplicative inverse via Fermat's Little Theorem: a^(primeMod-2) % primeMod.
// REQUIRES primeMod to be prime and a not divisible by primeMod.
long long modInvPrime(long long a, long long primeMod) {
    if (primeMod <= 1) {
        throw std::invalid_argument("Modulus must be greater than 1");
    }
    long long norm = a % primeMod;
    if (norm < 0) norm += primeMod;
    if (norm == 0) {
        throw std::invalid_argument("Modular inverse does not exist for 0");
    }
    return modPow(norm, primeMod - 2, primeMod);
}

// Deterministic 64-bit Miller-Rabin primality test.
inline bool isPrime64(long long n) {
    if (n < 2) return false;
    for (long long p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL, 31LL, 37LL}) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    long long d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    for (long long a : {2LL, 325LL, 9375LL, 28178LL, 450775LL, 9780504LL, 1795265022LL}) {
        if (a % n == 0) continue;
        long long x = modPow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulMod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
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
// REQUIRES prime MOD > 1 and 0 <= maxN < MOD. Enforces primality of MOD.
struct Combinatorics {
    int maxN;
    long long MOD;
    std::vector<long long> fact, inv_fact;

    Combinatorics(int maxN, long long mod)
        : maxN(maxN), MOD(mod),
          fact(maxN >= 0 ? static_cast<size_t>(maxN) + 1 : 0),
          inv_fact(maxN >= 0 ? static_cast<size_t>(maxN) + 1 : 0) {
        if (mod <= 1 || !isPrime64(mod)) {
            throw std::invalid_argument("Combinatorics requires a prime modulus > 1");
        }
        if (maxN < 0 || maxN >= mod) {
            throw std::invalid_argument("Must satisfy 0 <= maxN < mod");
        }
        fact[0] = 1;
        for (int i = 1; i <= maxN; ++i) {
            fact[i] = mulMod(fact[i - 1], i, MOD);
        }
        inv_fact[maxN] = modInvPrime(fact[maxN], MOD);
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
