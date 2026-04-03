/*
 * ==== Number Theoretic Transform (NTT) ====
 *
 * This is Fast Fourier Transform (FFT) over a finite field (modulo a prime).
 * It's used for O(N log N) polynomial multiplication without floating-point
 * precision errors.
 *
 * Core Idea:
 * - Same as FFT (divide and conquer, butterfly diagram), but all
 * calculations are `(mod P)`.
 * - Instead of complex "roots of unity" (e^2pi*i/N), we use integer
 * "primitive N-th roots of unity" `(mod P)`.
 * - This requires a special prime P, where (P-1) is divisible by a
 * large power of 2.
 * - The most common choice is P = 998244353.
 * - P - 1 = 998244352 = 119 * 2^23
 * - A primitive root `g` is 3.
 * - So, `g^((P-1)/N)` is a primitive N-th root for N up to 2^23.
 *
 * 
 *
 * Complexity:
 * - O(N log N) for multiplication, where N is the (power-of-2) degree.
 *
 * How to use:
 * 1. `NTT ntt;`
 * 2. `vector<long long> A = {1, 2, 3};` // 1 + 2x + 3x^2
 * 3. `vector<long long> B = {1, 1};`   // 1 + 1x
 * 4. `vector<long long> C = ntt.multiply(A, B);`
 * // C will be {1, 3, 5, 3} // 1 + 3x + 5x^2 + 3x^3
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Define int as long long for all CP
#define int long long

const int MOD = 998244353;
const int ROOT = 3; // Primitive root for MOD

// Modular Exponentiation
int power(int base, int exp) {
    int res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

// Modular Inverse
int modInverse(int n) {
    return power(n, MOD - 2);
}

class NTT {
public:
    // The core NTT function (Radix-2 Cooley-Tukey)
    void ntt(vector<int>& a, bool invert) {
        int n = a.size();
        
        // 1. Bit-reversal permutation
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1)
                j ^= bit;
            j ^= bit;
            if (i < j)
                swap(a[i], a[j]);
        }

        // 2. Butterfly operations
        for (int len = 2; len <= n; len <<= 1) {
            int wlen = power(ROOT, (MOD - 1) / len);
            if (invert)
                wlen = modInverse(wlen);
            for (int i = 0; i < n; i += len) {
                int w = 1;
                for (int j = 0; j < len / 2; j++) {
                    int u = a[i + j];
                    int v = (a[i + j + len / 2] * w) % MOD;
                    a[i + j] = (u + v) % MOD;
                    a[i + j + len / 2] = (u - v + MOD) % MOD;
                    w = (w * wlen) % MOD;
                }
            }
        }

        // 3. Scale by 1/N for inverse transform
        if (invert) {
            int n_inv = modInverse(n);
            for (int& x : a)
                x = (x * n_inv) % MOD;
        }
    }

    // Multiply two polynomials (vectors A and B)
    vector<int> multiply(const vector<int>& a, const vector<int>& b) {
        vector<int> fa = a, fb = b;
        int n = 1;
        // Find the next power of 2
        while (n < a.size() + b.size())
            n <<= 1;
        
        fa.resize(n);
        fb.resize(n);

        // Forward transform
        ntt(fa, false);
        ntt(fb, false);

        // Point-wise multiplication
        for (int i = 0; i < n; i++)
            fa[i] = (fa[i] * fb[i]) % MOD;

        // Inverse transform
        ntt(fa, true);

        // Resize to the correct final polynomial size
        fa.resize(a.size() + b.size() - 1);
        return fa;
    }
};


// --- Example Usage ---
int32_t main() {
    NTT ntt_solver;

    // A = 1 + 2x
    vector<int> A = {1, 2};
    // B = 1 + 3x
    vector<int> B = {1, 3};

    // (1 + 2x) * (1 + 3x) = 1 + 3x + 2x + 6x^2 = 1 + 5x + 6x^2
    vector<int> C = ntt_solver.multiply(A, B);

    cout << "A = {1, 2}" << endl;
    cout << "B = {1, 3}" << endl;
    cout << "C = A * B = { ";
    for (int x : C) {
        cout << x << " ";
    }
    cout << "}" << endl; // Expected: { 1, 5, 6 }

    return 0;
}