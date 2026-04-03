/*
 * ==== Graph Setup & Traversals (DFS/BFS) ====
 * Assumes an adjacency list representation.
 * 'adj' can store neighbors (for unweighted)
 * or pairs {neighbor, weight} (for weighted).
 */

// 1. Adjacency List Setup
int n, m; // n = nodes, m = edges
vector<vector<int>> adj; // For unweighted
vector<vector<pair<int, int>>> adj_weighted; // For weighted

// Call this to initialize
void init_graph(int num_nodes) {
    n = num_nodes;
    adj.assign(n + 1, vector<int>());
    adj_weighted.assign(n + 1, vector<pair<int, int>>());
}

// 2. Depth First Search (DFS)
vector<bool> visited;
void dfs(int u) {
    if (visited[u]) return;
    visited[u] = true;
    // Process node u (e.g., print, add to list)
    
    for (int v : adj[u]) {
        dfs(v);
    }
}
// To run:
// visited.assign(n + 1, false);
// dfs(start_node);


// 3. Breadth First Search (BFS)
// Returns vector of distances from start_node
vector<int> bfs(int start_node) {
    vector<int> dist(n + 1, -1); // -1 = unvisited
    queue<int> q;

    q.push(start_node);
    dist[start_node] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}


/*
 * ==== Dijkstra's Algorithm ====
 * Finds single-source shortest paths in a weighted graph.
 * Requires non-negative edge weights.
 * Uses a priority_queue (min-heap).
 */

const int INF = 1e18; // Use a large value for infinity

// Takes a weighted adjacency list 'adj' and a start node
// Returns a vector of shortest distances from 'start_node'
vector<int> dijkstra(int start_node, int n, const vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n + 1, INF);
    dist[start_node] = 0;

    // {distance, node} - min-heap
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start_node});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Optimization: if we've found a shorter path before, skip
        if (d > dist[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

/*
 * ==== Kruskal's Algorithm (MST) ====
 * Finds the Minimum Spanning Tree cost.
 * Requires a DSU (Disjoint Set Union) class.
 */

// Define an Edge structure
struct Edge {
    int u, v, weight;
    // Sort edges by weight
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Main function
int kruskal_mst(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end());
    
    DSU dsu(n); // Assumes DSU struct is defined
    int mst_cost = 0;
    int edges_in_mst = 0;

    for (const auto& edge : edges) {
        if (!dsu.same_set(edge.u, edge.v)) {
            dsu.unite(edge.u, edge.v);
            mst_cost += edge.weight;
            edges_in_mst++;
        }
    }

    // if (edges_in_mst != n - 1) {
    //     return -1; // Graph is not connected
    // }
    
    return mst_cost;
}