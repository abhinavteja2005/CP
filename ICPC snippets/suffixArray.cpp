/*
 * ==== Suffix Array and LCP Array ====
 *
 * A Suffix Array (SA) is a sorted array of all suffixes of a string.
 * An LCP Array (Longest Common Prefix) stores the length of the longest
 * common prefix between adjacent suffixes in the sorted suffix array.
 *
 * Core Idea (SA Construction):
 * - O(N log^2 N) or O(N log N) "doubling" algorithm.
 * - Start by sorting suffixes by their first char (k=0, length=1).
 * - Then sort by first 2 chars, then 4, 8, ... (2^k).
 * - To sort by 2^k, we use the sort order from 2^(k-1).
 * A suffix `s[i..]` of length 2^k is a pair: (s[i..i+2^(k-1)], s[i+2^(k-1)..i+2^k]).
 * We already have the "ranks" (equivalence classes) for these two halves
 * from the previous step. We just sort the pairs of ranks.
 *
 * Core Idea (LCP - Kasai's Algorithm):
 * - An O(N) algorithm that uses the SA.
 * - Key insight: `lcp[rank[i]] >= lcp[rank[i-1]] - 1`.
 * This means the LCP of one suffix `s[i..]` and its neighbor in the SA
 * is at least the LCP of the *previous* suffix `s[i-1..]` minus 1.
 *
 * Complexity:
 * - SA Build: O(N log N)
 * - LCP Build: O(N)
 *
 * How to use:
 * 1. `SuffixArray sa("banana");`
 * 2. `sa.build_suffix_array();`
 * 3. `sa.build_lcp_array();`
 * 4. Access the arrays: `sa.p` (Suffix Array), `sa.lcp` (LCP Array)
 *
 * Common Applications:
 * - Finding the Longest Repeated Substring: Max element in `sa.lcp`.
 * - Finding Distinct Substrings: Total substrings (N*(N+1)/2) minus the
 * sum of all elements in `sa.lcp`.
 * - String matching (can do what KMP does).
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct SuffixArray {
    string s;
    int n;
    vector<int> p; // The Suffix Array: p[i] = starting index of i-th suffix
    vector<int> c; // Equivalence classes
    vector<int> lcp; // The LCP Array

    SuffixArray(string text) : s(text) {
        s += "$"; // Append sentinel (must be smallest char)
        n = s.length();
        p.resize(n);
        c.resize(n);
    }

    // O(N log N) Suffix Array construction
    void build_suffix_array() {
        // k = 0 (sorting by 1 char)
        vector<pair<char, int>> a(n);
        for (int i = 0; i < n; ++i) a[i] = {s[i], i};
        sort(a.begin(), a.end());
        for (int i = 0; i < n; ++i) p[i] = a[i].second;
        c[p[0]] = 0;
        for (int i = 1; i < n; ++i) {
            c[p[i]] = c[p[i - 1]] + (a[i].first != a[i - 1].first);
        }

        // k -> k+1 (doubling phase)
        for (int k = 0; (1 << k) < n; ++k) {
            // Sort by the second half
            vector<pair<int, int>> pn(n);
            for (int i = 0; i < n; ++i) {
                pn[i] = {c[(p[i] + (1 << k)) % n], p[i]};
            }
            // Radix sort (or std::sort)
            // Using std::sort is O(N log N) here, making total O(N log^2 N)
            // A proper radix sort (count sort) makes this O(N log N) total
            sort(pn.begin(), pn.end());
            
            for (int i = 0; i < n; ++i) p[i] = pn[i].second;

            // Re-calculate equivalence classes
            vector<int> cn(n);
            cn[p[0]] = 0;
            for (int i = 1; i < n; ++i) {
                pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << k)) % n]};
                pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << k)) % n]};
                cn[p[i]] = cn[p[i - 1]] + (cur != prev);
            }
            c = cn;
        }
    }

    // O(N) LCP Array construction (Kasai's Algorithm)
    void build_lcp_array() {
        lcp.resize(n);
        int k = 0; // k = current LCP
        vector<int> rank(n); // Inverse of p: rank[i] = position of suffix 'i' in p
        for (int i = 0; i < n; ++i) rank[p[i]] = i;

        for (int i = 0; i < n; ++i) {
            if (rank[i] == n - 1) { // Last suffix in SA, no next suffix
                k = 0;
                continue;
            }
            // j = the index of the *next* suffix in the SA
            int j = p[rank[i] + 1];

            // Compare s[i+k..] and s[j+k..]
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                k++;
            }
            lcp[rank[i]] = k; // LCP(i, j)
            if (k > 0) k--; // Key insight
        }
    }

    void print() {
        cout << "i\tSA[i]\tLCP\tSuffix" << endl;
        cout << "------------------------------------------" << endl;
        for (int i = 0; i < n; ++i) {
            cout << i << "\t" << p[i] << "\t";
            if (i == 0) cout << "N/A\t";
            else cout << lcp[i-1] << "\t";
            cout << s.substr(p[i]) << endl;
        }
    }
};

// --- Example Usage ---
int main() {
    string text = "banana";
    SuffixArray sa(text);

    sa.build_suffix_array();
    sa.build_lcp_array();
    
    sa.print();
    // Expected Output (LCP is for suffix[i-1] and suffix[i]):
    // i  SA[i] LCP   Suffix
    // ------------------------------------------
    // 0  6     N/A   $
    // 1  5     0     a$
    // 2  3     1     ana$
    // 3  1     3     anana$
    // 4  0     0     banana$
    // 5  4     2     na$
    // 6  2     0     nana$

    return 0;
}