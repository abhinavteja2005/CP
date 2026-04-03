/*
    Author      : Abhinav Teja
    Template    : Standard CP Template (v1.0)
    Topics      : STL, Macros, Fast IO
*/

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define pf push_front
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define sz(x) ((int)(x).size())
#define sum_f(v) accumulate((v).begin(), (v).end(), 0LL)
#define max_f(v) *max_element((v).begin(), (v).end())
#define min_f(v) *min_element((v).begin(), (v).end())
#define uniq(v) (v).erase(unique(all(v)), (v).end())
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define print(v) for (auto &x : v) cout << x << ' '; cout << endl;

const int INF = 1e18;
const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 5;


void fastIO() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int inverse[MAXN + 1];
void precompinv() {
    inverse[1] = 1;
    for (int i = 2; i <= MAXN; i++)
        inverse[i] = inverse[MOD % i] * (MOD - MOD / i) % MOD;
}

int nCr(int n, int k) {
    if (k > n) return 0;
    return k == 0 ? 1 :nCr(n - 1, k - 1) * n % MOD * inverse[k] % MOD;
}

vector<bool> is_prime(MAXN, true);
vector<int> primes;

void sieve() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i < MAXN; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j < MAXN; j += i)
                is_prime[j] = false;
        }
    }
}

vector<int> get_factors(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}

vector<pair<int, int>> prime_factors(int n) {
    vector<pair<int, int>> res;
    for (int p : primes) {
        if (p * p > n) break;
        if (n % p == 0) {
            int cnt = 0;
            while (n % p == 0) {
                n /= p;
                ++cnt;
            }
            res.emplace_back(p, cnt);
        }
    }
    if (n > 1) res.emplace_back(n, 1); // remaining prime > sqrt(n)
    return res;
}

// Fast exponentiation (modular)
long long modpow(long long x, long long e, long long m = MOD) {
    long long res = 1;
    x %= m;
    while (e) {
        if (e & 1) res = (__int128)res * x % m;
        x = (__int128)x * x % m;
        e >>= 1;
    }
    return res;
}

int modinv(int a, int mod = MOD) {
    int res = 1, b = mod - 2;
    while (b > 0) {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }
    return res;
}


class SteveSmith {
public:
    void century() {   
        
    }
};


int32_t main() {
    fastIO();
    // precompinv(); // uncomment for ncr
    // sieve(); // uncomment for sieve
    int tt = 1;
    // cin >> tt; // UNCOMMENT FOR CF/CC
    /*
    USACO
        freopen("div7.in", "r", stdin);
        freopen("div7.out", "w", stdout);
    */
    while (tt--) {
        SteveSmith goat;
        goat.century();
    }

    return 0;
} 