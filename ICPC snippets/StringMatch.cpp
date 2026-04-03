/*
 * ==== String Algorithms (Class-based) ====
 *
 * This class provides static methods for common
 * advanced string algorithms used in CP.
 *
 * 1. KMP (Knuth-Morris-Pratt)
 * - computePi: Generates the prefix function (pi table / LPS array).
 * - kmpSearch: Finds all occurrences of a pattern in text.
 * - Complexity: O(N + M) for both.
 *
 * 2. Z-Function
 * - computeZ: Generates the Z-array.
 * - Z[i] = length of the longest substring starting at i
 * which is also a prefix of the string.
 * - Can be used for pattern matching (build s = P + "$" + T).
 * - Complexity: O(N)
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class StringAlgorithms {
public:
    /**
     * @brief Computes the KMP prefix function (pi table or LPS array).
     * @param pattern The pattern string.
     * @return A vector<int> `pi` where `pi[i]` is the length of the
     * longest proper prefix of pattern[0..i] that is also a
     * suffix of pattern[0..i].
     * @complexity O(M) where M is pattern length.
     */
    static vector<int> computePi(const string& pattern) {
        int m = pattern.length();
        vector<int> pi(m, 0);
        int j = 0; // Length of the previous longest prefix-suffix

        // Start from i=1 (i=0 is always 0)
        for (int i = 1; i < m; ++i) {
            // If characters don't match, fall back using the pi table
            while (j > 0 && pattern[i] != pattern[j]) {
                j = pi[j - 1];
            }

            // If characters match, increment the length
            if (pattern[i] == pattern[j]) {
                j++;
            }

            pi[i] = j;
        }
        return pi;
    }

    /**
     * @brief Finds all occurrences of a pattern in text using KMP.
     * @param text The text string to search in.
     * @param pattern The pattern string to search for.
     * @return A vector<int> containing all 0-indexed starting
     * positions of the pattern in the text.
     * @complexity O(N + M) where N=text length, M=pattern length.
     */
    static vector<int> kmpSearch(const string& text, const string& pattern) {
        int n = text.length();
        int m = pattern.length();
        if (m == 0) return {};

        vector<int> pi = computePi(pattern);
        vector<int> occurrences;
        int j = 0; // Index for pattern

        for (int i = 0; i < n; ++i) {
            // If characters don't match, fall back in the pattern
            while (j > 0 && text[i] != pattern[j]) {
                j = pi[j - 1];
            }

            // If characters match, advance pattern index
            if (text[i] == pattern[j]) {
                j++;
            }

            // If we've matched the entire pattern
            if (j == m) {
                occurrences.push_back(i - m + 1); // Store start index
                j = pi[j - 1]; // Reset for next match (allowing overlap)
            }
        }
        return occurrences;
    }

    /**
     * @brief Computes the Z-function (Z-array) for a string.
     * @param s The input string.
     * @return A vector<int> `z` where `z[i]` is the length of the
     * longest substring starting at s[i] that is also a
     * prefix of s. z[0] is defined as 0.
     * @complexity O(N) where N is string length.
     */
    static vector<int> computeZ(const string& s) {
        int n = s.length();
        vector<int> z(n, 0);
        int l = 0, r = 0; // [l, r] is the current "Z-box" (rightmost match)

        for (int i = 1; i < n; ++i) {
            // Case 1: i is inside the current Z-box [l, r]
            if (i <= r) {
                // We can reuse the value from z[i - l]
                z[i] = min(r - i + 1, z[i - l]);
            }
            
            // Case 2 (or extension of Case 1):
            // Naively extend the match from z[i]
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
                z[i]++;
            }

            // Case 3: We found a Z-box that extends past the old 'r'
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }
        return z;
    }
};

// --- Example Main Function ---
// (Comment this out when copy-pasting to your template)
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text = "ababa";
    string pattern = "aba";

    cout << "---- KMP Algorithm ----" << endl;
    cout << "Text: " << text << endl;
    cout << "Pattern: " << pattern << endl;

    vector<int> pi = StringAlgorithms::computePi(pattern);
    cout << "Pi table for 'aba': [ ";
    for (int p : pi) cout << p << " ";
    cout << "]" << endl; // Should be [ 0 0 1 ]

    vector<int> matches = StringAlgorithms::kmpSearch(text, pattern);
    cout << "Pattern found at indices: [ ";
    for (int m : matches) cout << m << " ";
    cout << "]" << endl; // Should be [ 0 2 ]


    cout << "\n---- Z-Function ----" << endl;
    string z_str = "aabxaab";
    cout << "String: " << z_str << endl;
    
    vector<int> z = StringAlgorithms::computeZ(z_str);
    cout << "Z-array: [ ";
    for (int val : z) cout << val << " ";
    cout << "]" << endl; // Should be [ 0 1 0 0 3 1 0 ]
    
    return 0;
}