/*
 * ==== Sieve & Combinatorics ====
 * Precomputes primes, smallest prime factor (spf) for
 * O(log n) prime factorization.
 * Precomputes factorials and inverse factorials for O(1) nCr queries.
 */

const int MAXN = 1e6 + 5; // Max limit for sieve and factorials

struct NumberTheory {
    vector<int> primes;
    vector<int> spf; // Smallest Prime Factor
    vector<mint> fact;
    vector<mint> invFact;

    NumberTheory(int n = MAXN - 1) {
        // Sieve
        spf.assign(n + 1, 0);
        iota(spf.begin(), spf.end(), 0); // Fill with 0, 1, 2, ...
        for (int i = 2; i * i <= n; ++i) {
            if (spf[i] == i) { // i is prime
                for (int j = i * i; j <= n; j += i) {
                    if (spf[j] == j) { // Only set if not set before
                        spf[j] = i;
                    }
                }
            }
        }
        for (int i = 2; i <= n; ++i) {
            if (spf[i] == i) {
                primes.push_back(i);
            }
        }

        // Factorials
        fact.resize(n + 1);
        invFact.resize(n + 1);
        fact[0] = 1;
        invFact[0] = 1;
        for (int i = 1; i <= n; ++i) {
            fact[i] = fact[i - 1] * i;
        }
        invFact[n] = inv(fact[n]); // Calculate inverse of n!
        for (int i = n - 1; i >= 1; --i) {
            invFact[i] = invFact[i + 1] * (i + 1);
        }
    }

    // Get prime factorization in O(log n)
    map<int, int> getPrimeFactorization(int n) {
        map<int, int> factors;
        while (n > 1) {
            factors[spf[n]]++;
            n /= spf[n];
        }
        return factors;
    }

    // Get nCr % MOD in O(1) after precomputation
    mint nCr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[r] * invFact[n - r];
    }
};