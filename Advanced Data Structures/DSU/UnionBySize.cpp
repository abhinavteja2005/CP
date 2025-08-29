#include <vector>
#include <algorithm>

vector<int> parent(n + 1, - 1); // the parent[i] contains parent to i
vector<int> size(n + 1, - 1);

// we use size and here we optimise union_set by making larger tree's parent as main parent

void make_set(int v){
    parent[v] = v;
    size[v] = 1;
}

// path compression
int find_set(int v){
    if(parent[v] == v) return v;
    return parent[v] = find_set(parent[v]); 
}

// union by size
void union_set(int a, int b){
    a = find_set(a);
    b = find_set(b);
    if(a != b){
        if(size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
}

/*
As mentioned before, if we combine both optimizations - path compression with union by size / rank - we will reach nearly constant time queries. It turns out, that the final amortized time complexity is  
$O(\alpha(n))$ , where  
$\alpha(n)$  is the inverse Ackermann function, which grows very slowly. In fact it grows so slowly, that it doesn't exceed  
$4$  for all reasonable  
$n$  (approximately  
$n < 10^{600}$ ).

Amortized complexity is the total time per operation, evaluated over a sequence of multiple operations. The idea is to guarantee the total time of the entire sequence, while allowing single operations to be much slower then the amortized time. E.g. in our case a single call might take  
$O(\log n)$  in the worst case, but if we do  
$m$  such calls back to back we will end up with an average time of  
$O(\alpha(n))$ .

We will also not present a proof for this time complexity, since it is quite long and complicated.

Also, it's worth mentioning that DSU with union by size / rank, but without path compression works in  
$O(\log n)$  time per query.
*/