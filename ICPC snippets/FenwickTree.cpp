/*
 * ==== Fenwick Tree (BIT) ====
 * For O(log n) point updates and range sum queries.
 * 1-indexed for easier implementation.
 */

struct FenwickTree {
    vector<int> bit;
    int n;

    FenwickTree(int n) {
        this->n = n;
        bit.assign(n + 1, 0);
    }

    // Add 'val' to index 'idx'
    void update(int idx, int val) {
        for (; idx <= n; idx += idx & (-idx))
            bit[idx] += val;
    }

    // Get sum from 1 to 'idx'
    int query(int idx) {
        int sum = 0;
        for (; idx > 0; idx -= idx & (-idx))
            sum += bit[idx];
        return sum;
    }

    // Get sum of range [L, R]
    int range_query(int l, int r) {
        return query(r) - query(l - 1);
    }
};