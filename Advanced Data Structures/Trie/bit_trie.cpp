#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    vector<Node*> child;
    int cnt;

    Node() {
        child.resize(2, nullptr);
        cnt = 0;
    }
};

class Trie {
private:
    Node* root;

public:
    Trie() {
        root = new Node();
    }

    void insert(int n) {
        Node* cur = root;
        for (int i = 31; i >= 0; i--) {
            cur->cnt++;
            int x = (n >> i) & 1;
            if (!cur->child[x]) {
                cur->child[x] = new Node();
            }
            cur = cur->child[x];
        }
        cur->cnt++;
    }

    void remove(int n) {
        Node* cur = root;
        for (int i = 31; i >= 0; i--) {
            cur->cnt--;
            int x = (n >> i) & 1;
            cur = cur->child[x];
        }
        cur->cnt--;
    }

    // Optional: Find maximum XOR with number x
    int maxXOR(int x) {
        Node* cur = root;
        int res = 0;
        for (int i = 31; i >= 0; i--) {
            int b = (x >> i) & 1;
            int opposite = b ^ 1;
            if (cur->child[opposite] && cur->child[opposite]->cnt > 0) {
                res |= (1 << i);
                cur = cur->child[opposite];
            } else {
                cur = cur->child[b];
            }
        }
        return res;
    }
};
