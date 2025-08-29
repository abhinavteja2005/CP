#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;

const int INF = 1e9;

void prim(int start, vector<vector<pii>>& adj, int n) {
    vector<int> key(n, INF);        // Minimum weight to connect to MST
    vector<int> parent(n, -1);      // Store parent of each node
    vector<bool> inMST(n, false);   // Track whether node is included
    priority_queue<pii, vector<pii>, greater<pii>> pq; // {weight, node}

    key[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        for (auto [v, w] : adj[u]) {
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    // Total weight of MST
    int totalWeight = 0;
    for (int i = 0; i < n; ++i) {
        if (parent[i] != -1) {
            cout << "Edge: " << parent[i] << " - " << i << " (Weight: " << key[i] << ")\n";
            totalWeight += key[i];
        }
    }
    cout << "Total MST Weight: " << totalWeight << "\n";
}
