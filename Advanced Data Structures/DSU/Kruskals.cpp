#include <bits/stdc++.h>
using namespace std;

// DSU Class (as you already wrote)
class DSU {
private:
    vector<int> parent, size;
public:
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 0; i <= n; ++i) parent[i] = i;
    }

    int find_set(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = find_set(parent[v]);
    }

    bool union_sets(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a == b) return false; // Already connected, would form cycle

        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

// Kruskal’s Algorithm Function
int kruskalMST(int n, vector<vector<int>>& edges) {
    DSU dsu(n);
    // Sort edges by weight: edges = {u, v, weight}
    sort(edges.begin(), edges.end(), [](auto &a, auto &b) {
        return a[2] < b[2];
    });

    int mst_weight = 0;
    vector<vector<int>> mst_edges;

    for (auto &edge : edges) {
        int u = edge[0], v = edge[1], wt = edge[2];
        if (dsu.union_sets(u, v)) {
            mst_weight += wt;
            mst_edges.push_back({u, v, wt});
        }
    }

    cout << "Edges in MST:\n";
    for (auto &e : mst_edges)
        cout << e[0] << " -- " << e[1] << " == " << e[2] << "\n";

    return mst_weight;
}

int main() {
    int n = 5;
    vector<vector<int>> edges = {
        {1, 2, 3},
        {1, 3, 4},
        {2, 3, 1},
        {2, 4, 2},
        {3, 4, 5},
        {3, 5, 6},
        {4, 5, 7}
    };

    int mst_cost = kruskalMST(n, edges);
    cout << "Total cost of MST: " << mst_cost << "\n";
    return 0;
}
