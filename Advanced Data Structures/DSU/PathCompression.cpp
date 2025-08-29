#include <vector>
#include <algorithm>

vector<int> parent(n + 1, - 1); // the parent contains 
void make_set(int v){
    parent[v] = v;
}

// here we try to reduce the number of chain type of graphs, by connecting everything to the main parent of the graph
// like we try to make as many less parents as possible

int find_set(int v){
    if(parent[v] == v) return v;
    return parent[v] = find_set(parent[v]); // path compression
}
// makes this O(logn) , still better than O(n)

void union_set(int a, int b){
    a = find_set(a);
    b = find_set(b);
    if(a != b){
        parent[b] = a;
    }
}

