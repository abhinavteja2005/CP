/*
queries:
1. update pos x with v
2. min of range and count of min
*/

#include <iostream>
#include <vector>
using namespace std;

class SegmentTree {
private:
    int n;
    vector<int> arr;
    vector<pair<int, int>> t;

    pair<int, int> merge(const pair<int, int>& a, const pair<int, int>& b){
        if(a.first == b.first){
            return {a.first, a.second + b.second};
        }else if(a.first < b.first){
            return a;
        }else{
            return b;
        }
    }

    void build(int idx, int l, int r) {
        if (l == r) {
            t[idx] = {arr[l], 1};
            return;
        }
        int mid = (l + r) / 2;
        build(2 * idx, l, mid);
        build(2 * idx + 1, mid + 1, r);
        t[idx] = merge(t[2 * idx], t[2 * idx + 1]);
    }

    void update(int idx, int l, int r, int pos, int val) {
        if (pos < l || pos > r) return;
        if (l == r) {
            t[idx] = {val, 1};
            arr[l] = val;
            return;
        }
        int mid = (l + r) / 2;
        update(2 * idx, l, mid, pos, val);
        update(2 * idx + 1, mid + 1, r, pos, val);
        t[idx] = merge(t[2 * idx], t[2 * idx + 1]);
    }

    pair<int, int> query(int idx, int l, int r, int lq, int rq) {
        if (r < lq || l > rq) return {INT_MAX, 0};
        if (lq <= l && r <= rq) return t[idx];  // we need to take this part (this segment)
        int mid = (l + r) / 2;
        return merge(query(2 * idx, l, mid, lq, rq), query(2 * idx + 1, mid + 1, r, lq, rq));
    }

public:
    SegmentTree(const vector<int>& input) {
        n = input.size();
        arr = input;
        t.resize(4 * n);  // take 4*N as seg tree size (1 based indexing)
        build(1, 0, n - 1);
    }

    void update(int pos, int val) {
        update(1, 0, n - 1, pos, val);
    }

    int query(int lq, int rq) {
        return query(1, 0, n - 1, lq, rq);
    }

    void print_tree() {
        for (int i = 1; i < 2 * n; i++) {
            cout << t[i] << " ";
        }
        cout << "\n";
    }
};

void solve() {
    int n;
    cin >> n;
    vector<int> input(n);
    for (int i = 0; i < n; i++) cin >> input[i];

    SegmentTree st(input);

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx, val;
            cin >> idx >> val;
            st.update(idx, val);
        } else {
            int l, r;
            cin >> l >> r;
            auto [min_val, count] = st.query(l, r);
            cout << "Min: " << min_val << ", Count: " << count << '\n';
        }
    }
}

int main(){
    solve();
    return 0;
}