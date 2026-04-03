/*
 * ==== Longest Common Subsequence (LCS) ====
 * Finds the length of the LCS of two strings s1 and s2.
 * Time: O(n*m), Space: O(n*m)
 */

int lcs(string& s1, string& s2) {
    int n = s1.length();
    int m = s2.length();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n][m];
}

/*
 * ==== 0/1 Knapsack (Space Optimized) ====
 * Finds max value given 'n' items with weights and values
 * and a max capacity 'W'.
 * Time: O(n*W), Space: O(W)
 */

int knapsack(int W, vector<int>& weights, vector<int>& values) {
    int n = weights.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        // Iterate backwards to avoid using the same item twice
        for (int w = W; w >= weights[i]; w--) {
            dp[w] = max(dp[w], values[i] + dp[w - weights[i]]);
        }
    }
    return dp[W];
}