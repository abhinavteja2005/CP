#include <vector>
#include <algorithm>
/*
three ops are there:
1. make_set(v) : creates a set containing v
2. union_set(a, b) : combines the sets containing the elements a and b
3. find_set(v) : finds the leader of the set containing element v
*/

// the above ops can be done in O(1) on avg

// let us look at the naive implementation

vector<int> parent(n + 1, - 1); // the parent contains 

void make_set(int v){
    parent[v] = v;
}

int find_set(int v){
    if(parent[v] == v) return v;
    return find_set(parent[v]);
}

void union_set(int a, int b){
    a = find_set(a);
    b = find_set(b);
    if(a != b){
        parent[b] = a;
    }
}

// the above takes O(n) in worst case for find_set, making it again O(n) for union_set, can we make it better?



