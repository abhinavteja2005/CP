/*
queries:
1. l r v: for i = l to r increase a[i] by v, i.e a[i] += v
2. x : find a[x]
*/

// solution 1: use difference arrays
#include <iostream>
#include <vector>
using namespace std;

class SegmentTree {
private:
    int n;
    vector<int> diff;      // difference array (stored conceptually)
    vector<int> t;         // segment tree for diff[]

    void build(int idx, int l, int r) {
        if (l == r) {
            t[idx] = diff[l];
            return;
        }
        int mid = (l + r) / 2;
        build(2 * idx, l, mid);
        build(2 * idx + 1, mid + 1, r);
        t[idx] = t[2 * idx] + t[2 * idx + 1];
    }

    void update(int idx, int l, int r, int pos, int val) {
        if (pos < l || pos > r) return;
        if (l == r) {
            t[idx] += val;
            diff[l] += val;
            return;
        }
        int mid = (l + r) / 2;
        update(2 * idx, l, mid, pos, val);
        update(2 * idx + 1, mid + 1, r, pos, val);
        t[idx] = t[2 * idx] + t[2 * idx + 1];
    }

    int prefix_query(int idx, int l, int r, int q) {
        // query sum of diff[0..q]
        if (r < 0 || l > q) return 0;
        if (l >= 0 && r <= q) return t[idx];
        int mid = (l + r) / 2;
        return prefix_query(2 * idx, l, mid, q) +
               prefix_query(2 * idx + 1, mid + 1, r, q);
    }

public:
    SegmentTree(int _n) {
        n = _n;
        diff.assign(n, 0);         // initialize all as 0
        t.assign(4 * n, 0);
        build(1, 0, n - 1);
    }

    void range_add(int l, int r, int v) {
        update(1, 0, n - 1, l, v);
        if (r + 1 < n) update(1, 0, n - 1, r + 1, -v);
    }

    int point_query(int x) {
        return prefix_query(1, 0, n - 1, x);
    }
};

void solve1() {
    int n, q;
    cin >> n;
    SegmentTree st(n);

    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            // Range add: a[l..r] += v
            int l, r, v;
            cin >> l >> r >> v;
            st.range_add(l, r, v);
        } else {
            // Query a[x]
            int x;
            cin >> x;
            cout << st.point_query(x) << '\n';
        }
    }
}



int main() {
    solve1();
    solve2();
    return 0;
}
