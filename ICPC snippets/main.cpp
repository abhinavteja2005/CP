/*
 * ==== Standard ICPC Preamble ====
 * Includes all standard libraries.
 * Defines int to long long.
 * Sets up fast I/O.
 */

#include <bits/stdc++.h>
using namespace std;

// This is the most important define.
#define int long long

// Main function setup for fast I/O
int main() {
    // These two lines are for fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Your code starts here
    int t;
    cin >> t;
    while (t--) {
        // Solve each test case
    }

    return 0;
}

// Common helper functions that can be global
// Binary Exponentiation (for regular integers)
int power(int base, int exp) {
    int res = 1;
    base %= LLONG_MAX; // Use LLONG_MAX or a problem-specific MOD
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base);
        base = (base * base);
        exp /= 2;
    }
    return res;
}