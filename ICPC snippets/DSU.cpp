/*
 * ==== Disjoint Set Union (DSU) ====
 * Implements find (with path compression)
 * and unite (with union by size).
 * Almost constant time O(α(n)) per operation.
 */

struct DSU {
    vector<int> parent;
    vector<int> sz; // size of component

    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0); // Each node is its own parent
        sz.assign(n + 1, 1); // Each component has size 1
    }

    // Find set representative (with path compression)
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    // Unite two sets (with union by size)
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            // Attach smaller tree to larger tree
            if (sz[root_i] < sz[root_j])
                swap(root_i, root_j);
            parent[root_j] = root_i;
            sz[root_i] += sz[root_j];
        }
    }

    bool same_set(int i, int j) {
        return find(i) == find(j);
    }

    int get_size(int i) {
        return sz[find(i)];
    }
};