/*
 * ==== Dinic's Algorithm for Maximum Flow ====
 *
 * This is the standard, fast algorithm for solving max-flow problems in contests.
 * It's significantly faster than Edmonds-Karp.
 *
 * Core Idea:
 * 1. Repeatedly build a "level graph" using BFS (a graph containing only
 * edges that lead to a node one level further from the source).
 * 2. Find "blocking flows" in this level graph using multiple DFS pushes.
 * A blocking flow is one where no more flow can be pushed along the
 * paths found in the current level graph.
 * 3. Repeat until the BFS can no longer reach the sink from the source.
 *
 * Complexity:
 * - O(V^2 * E) in general.
 * - O(V * E^2) is also a (looser) bound.
 * - O(V * E * log U) for unit capacity graphs (U=max capacity).
 * - O(V^1/2 * E) for bipartite matching.
 *
 * How to use:
 * 1. Create a `Dinic` object: `Dinic flow(N);` (where N = num nodes)
 * 2. Add edges: `flow.add_edge(u, v, capacity);`
 * - For undirected graphs, add two edges:
 * `flow.add_edge(u, v, cap);`
 * `flow.add_edge(v, u, cap);`
 * 3. Call `flow.max_flow(source, sink);`
 *
 * Common Applications:
 * - Max Flow (obviously)
 * - Min Cut (by the Max-Flow Min-Cut Theorem, the max flow = min cut)
 * - Bipartite Matching (create a source 's' and sink 't', link 's' to all
 * nodes in set A, link all nodes in set B to 't', and add edges for the
 * bipartite graph from A to B, all with capacity 1).
 * - Many resource allocation and assignment problems.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// Use long long for flow capacity
using Flow = long long;

const Flow INF = 1e18;

struct Dinic {
    struct Edge {
        int to;      // Neighbor node
        int rev;     // Index of the reverse edge in `adj[to]`
        Flow cap;    // Current remaining capacity
        Flow orig_cap; // Original capacity (for inspection)
    };

    int n; // Number of nodes
    vector<vector<Edge>> adj;
    vector<int> level; // Stores level in the level graph (BFS depth)
    vector<int> ptr;   // "Pointer" for DFS to avoid re-visiting dead ends

    Dinic(int n) : n(n), adj(n) {}

    // Add a directed edge from u to v with capacity
    void add_edge(int u, int v, Flow capacity) {
        if (u == v) return;
        Edge forward = {v, (int)adj[v].size(), capacity, capacity};
        Edge backward = {u, (int)adj[u].size(), 0, 0}; // Reverse edge has 0 capacity
        adj[u].push_back(forward);
        adj[v].push_back(backward);
    }

    // 1. Build the level graph
    bool bfs(int s, int t) {
        level.assign(n, -1); // Reset levels
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& edge : adj[u]) {
                // If neighbor 'v' hasn't been visited and there's capacity
                if (level[edge.to] == -1 && edge.cap > 0) {
                    level[edge.to] = level[u] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[t] != -1; // Return true if sink 't' is reachable
    }

    // 2. Push a blocking flow
    Flow dfs(int u, int t, Flow pushed) {
        if (pushed == 0) return 0;
        if (u == t) return pushed; // Reached sink

        // Use 'ptr' to avoid re-checking edges that are saturated
        for (int& cid = ptr[u]; cid < adj[u].size(); ++cid) {
            auto& edge = adj[u][cid];
            int v = edge.to;

            // Check if 'v' is in the next level and there's capacity
            if (level[v] != level[u] + 1 || edge.cap == 0) continue;

            Flow tr = dfs(v, t, min(pushed, edge.cap));
            if (tr == 0) continue; // This path is blocked

            edge.cap -= tr; // Subtract flow from forward edge
            adj[v][edge.rev].cap += tr; // Add flow to backward edge
            return tr; // Return the flow we pushed
        }
        return 0; // No path found from this node
    }

    // 3. Main max_flow function
    Flow max_flow(int s, int t) {
        Flow total_flow = 0;
        // While a path exists from s to t in the residual graph...
        while (bfs(s, t)) {
            ptr.assign(n, 0); // Reset DFS pointers
            // ...push as much flow as possible (a "blocking flow")
            while (Flow pushed = dfs(s, t, INF)) {
                total_flow += pushed;
            }
        }
        return total_flow;
    }
};

// --- Example Usage ---
int main() {
    // 6 nodes (0=s, 5=t)
    int N = 6;
    int S = 0;
    int T = 5;
    Dinic flow_solver(N);

    // From Wikipedia example
    flow_solver.add_edge(0, 1, 10);
    flow_solver.add_edge(0, 2, 10);
    flow_solver.add_edge(1, 2, 2);
    flow_solver.add_edge(1, 3, 4);
    flow_solver.add_edge(1, 4, 8);
    flow_solver.add_edge(2, 4, 9);
    flow_solver.add_edge(3, 5, 10);
    flow_solver.add_edge(4, 3, 6);
    flow_solver.add_edge(4, 5, 10);

    Flow result = flow_solver.max_flow(S, T);
    cout << "Maximum flow: " << result << endl; // Expected: 19

    return 0;
}