/*
 * ==== Segment Tree (with Lazy Propagation) ====
 * Template for Range Sum Query with Range Add Updates.
 * All operations are O(log n).
 */

struct SegTree {
    int n;
    vector<int> tree;
    vector<int> lazy; // lazy[i] = value to add to range of node i

    SegTree(int size) {
        n = size;
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void push(int v, int tl, int tr) {
        if (lazy[v] == 0) return;
        tree[v] += (tr - tl + 1) * lazy[v]; // Apply lazy value to current node
        if (tl != tr) { // If not a leaf, propagate to children
            lazy[2 * v] += lazy[v];
            lazy[2 * v + 1] += lazy[v];
        }
        lazy[v] = 0; // Clear lazy value
    }

    // Add 'add_val' to all elements in range [l, r]
    void update_range(int v, int tl, int tr, int l, int r, int add_val) {
        push(v, tl, tr); // Apply pending updates
        if (l > r) return; // Invalid range
        if (l == tl && r == tr) { // Node range is fully inside update range
            lazy[v] += add_val;
            push(v, tl, tr);
        } else {
            int tm = (tl + tr) / 2;
            // Recurse left
            update_range(2 * v, tl, tm, l, min(r, tm), add_val);
            // Recurse right
            update_range(2 * v + 1, tm + 1, tr, max(l, tm + 1), r, add_val);
            tree[v] = tree[2 * v] + tree[2 * v + 1]; // Merge results
        }
    }

    // Query sum of range [l, r]
    int query_sum(int v, int tl, int tr, int l, int r) {
        if (l > r) return 0; // Invalid range
        push(v, tl, tr); // Apply pending updates
        if (l == tl && r == tr) { // Node range is fully inside query range
            return tree[v];
        }
        int tm = (tl + tr) / 2;
        return query_sum(2 * v, tl, tm, l, min(r, tm)) +
               query_sum(2 * v + 1, tm + 1, tr, max(l, tm + 1), r);
    }
    
    // Public-facing wrapper functions (use 0-based indexing)
    void update(int l, int r, int add_val) {
        update_range(1, 0, n - 1, l, r, add_val);
    }
    int query(int l, int r) {
        return query_sum(1, 0, n - 1, l, r);
    }
};