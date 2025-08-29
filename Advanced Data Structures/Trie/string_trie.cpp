#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class TrieNode {
public:
    vector<TrieNode*> child;
    int prefix; // number of strings with that prefix
    vector<string> wend; // list of words ending at this node

    TrieNode() {
        prefix = 0;
        child.resize(26, nullptr);
    }
};

class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& s) {
        TrieNode* cur = root;
        for (char c : s) {
            cur->prefix++;
            int x = c - 'a';
            if (cur->child[x] == nullptr) {
                cur->child[x] = new TrieNode();
            }
            cur = cur->child[x];
        }
        cur->prefix++; // count full word also
        cur->wend.push_back(s);
    }

    bool find(const string& s) {
        TrieNode* cur = root;
        for (char c : s) {
            int x = c - 'a';
            if (cur->child[x] == nullptr) return false;
            cur = cur->child[x];
        }
        return !cur->wend.empty(); // word ends here
    }

    void remove(const string& s) {
        if (!find(s)) return;
        TrieNode* cur = root;
        for (char c : s) {
            cur->prefix--;
            int x = c - 'a';
            cur = cur->child[x];
        }
        // Remove the word from wend vector
        auto& endings = cur->wend;
        auto it = std::find(endings.begin(), endings.end(), s);
        if (it != endings.end()) {
            endings.erase(it);
        }
    }

    int countPrefix(const string& p) {
        TrieNode* cur = root;
        for (char c : p) {
            int x = c - 'a';
            if (cur->child[x] == nullptr) return 0;
            cur = cur->child[x];
        }
        return cur->prefix;
    }

    void dfs(TrieNode* node, vector<string>& result) {
        for (auto word : node->wend) {
            result.push_back(word);
        }
        for (int i = 0; i < 26; ++i) {
            if (node->child[i]) {
                dfs(node->child[i], result);
            }
        }
    }

    vector<string> query(const string& prefix) {
        TrieNode* cur = root;
        for (char c : prefix) {
            int x = c - 'a';
            if (cur->child[x] == nullptr) return {}; // no such prefix
            cur = cur->child[x];
        }
        vector<string> result;
        dfs(cur, result);
        return result;
    }
};
 

int main() {
    Trie trie;

    // Insert words into the Trie
    trie.insert("apple");
    trie.insert("app");
    trie.insert("apex");
    trie.insert("bat");
    trie.insert("banana");
    trie.insert("band");
    trie.insert("bandit");

    // Search test
    cout << "Search 'app': " << (trie.find("app") ? "Found" : "Not Found") << endl;
    cout << "Search 'appl': " << (trie.find("appl") ? "Found" : "Not Found") << endl;
    cout << "Search 'bandit': " << (trie.find("bandit") ? "Found" : "Not Found") << endl;

    // Count prefixes
    cout << "Words with prefix 'ap': " << trie.countPrefix("ap") << endl;
    cout << "Words with prefix 'ban': " << trie.countPrefix("ban") << endl;
    cout << "Words with prefix 'z': " << trie.countPrefix("z") << endl;

    // Query all words with given prefix
    vector<string> wordsWithPrefix = trie.query("ban");
    cout << "\nWords with prefix 'ban':" << endl;
    for (const string& word : wordsWithPrefix) {
        cout << word << endl;
    }

    // Delete a word
    trie.remove("bandit");
    cout << "\nAfter removing 'bandit':" << endl;
    cout << "Search 'bandit': " << (trie.find("bandit") ? "Found" : "Not Found") << endl;

    // Query again after deletion
    wordsWithPrefix = trie.query("ban");
    cout << "\nWords with prefix 'ban' after deletion:" << endl;
    for (const string& word : wordsWithPrefix) {
        cout << word << endl;
    }

    return 0;
}
