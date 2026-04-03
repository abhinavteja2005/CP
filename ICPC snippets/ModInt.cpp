/*
 * ==== Modular Arithmetic ====
 * A struct 'ModInt' that overloads operators
 * for automatic modular arithmetic.
 */

const int MOD = 1e9 + 7; // Or 998244353, or as given

struct mint {
    int val;

    mint(int v = 0) {
        val = v % MOD;
        if (val < 0) val += MOD;
    }

    mint operator-() const { return mint(-val); }
    mint& operator+=(const mint& o) {
        val += o.val;
        if (val >= MOD) val -= MOD;
        return *this;
    }
    mint& operator-=(const mint& o) {
        val -= o.val;
        if (val < 0) val += MOD;
        return *this;
    }
    mint& operator*=(const mint& o) {
        val = (val * o.val) % MOD;
        return *this;
    }
    
    // Modular Exponentiation
    friend mint power(mint base, int exp) {
        mint res = 1;
        base.val %= MOD;
        while (exp > 0) {
            if (exp % 2 == 1) res *= base;
            base *= base;
            exp /= 2;
        }
        return res;
    }

    // Modular Inverse (using Fermat's Little Theorem)
    friend mint inv(mint i) { return power(i, MOD - 2); }

    mint& operator/=(const mint& o) { return *this *= inv(o); }

    friend mint operator+(const mint& a, const mint& b) { return mint(a) += b; }
    friend mint operator-(const mint& a, const mint& b) { return mint(a) -= b; }
    friend mint operator*(const mint& a, const mint& b) { return mint(a) *= b; }
    friend mint operator/(const mint& a, const mint& b) { return mint(a) /= b; }

    friend istream& operator>>(istream& is, mint& m) {
        is >> m.val;
        m.val %= MOD;
        if (m.val < 0) m.val += MOD;
        return is;
    }
    friend ostream& operator<<(ostream& os, const mint& m) {
        os << m.val;
        return os;
    }
};