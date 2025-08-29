
/*
Problem Summary:
    There is a set A of n positive integers, each ≤ K.
    There is a pile of K stones.
    Two players (X and Y) take turns.
    On a turn, a player removes a stones, where a is from set A (i.e., a ∈ A).
    The player unable to make a move (because the pile has fewer stones than the smallest a) loses.
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, K;
    cin >> n >> K;
    vector<int> A(n);
    for (int i = 0; i < n; ++i) cin >> A[i];

    vector<bool> dp(K + 1, false); // dp[k] = true if the player whose turn it is can win with k stones

    for (int k = 1; k <= K; ++k) {
        for (int a : A) {
            if (k - a >= 0 && !dp[k - a]) {
                dp[k] = true;
                break;
            }
        }
    }

    if (dp[K])
        cout << "First" << endl;  // X (first player) can win
    else
        cout << "Second" << endl; // Y (second player) wins
    return 0;
}
