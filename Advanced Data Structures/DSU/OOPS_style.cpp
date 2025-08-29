#include <vector>
#include <algorithm>
#include <iostream>

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> size;

public:
    // Constructor: initializes n elements (0-based or 1-based)
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 0; i <= n; ++i)
            parent[i] = i;
    }

    // Find the representative (with path compression)
    int find_set(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = find_set(parent[v]);
    }

    // Union by size
    void union_sets(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) {
            if (size[a] < size[b])
                std::swap(a, b);
            parent[b] = a;
            size[a] += size[b];
        }
    }

    // Optional: get the size of the set containing v
    int get_size(int v) {
        return size[find_set(v)];
    }
};

int main() {
    DSU dsu(10); // elements from 0 to 10

    dsu.union_sets(1, 2);
    dsu.union_sets(2, 3);
    dsu.union_sets(4, 5);

    if (dsu.find_set(1) == dsu.find_set(3))
        std::cout << "1 and 3 are in the same set\n";
    
    std::cout << "Size of set containing 1: " << dsu.get_size(1) << "\n";

    return 0;
}

