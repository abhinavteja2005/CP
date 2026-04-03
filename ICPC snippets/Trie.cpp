/*
 * ==== Aho-Corasick Algorithm ====
 *
 * This algorithm is the "KMP for multiple patterns."
 * It builds a "string matching automaton" from a dictionary of patterns.
 *
 * Core Idea:
 * 1. Build a Trie (prefix tree) containing all the pattern strings.
 * 2. Compute "failure links" (suffix links). The failure link for a
 * node 'u' (representing string 's') points to the node representing
 * the longest proper suffix of 's' that is also a prefix of some pattern.
 * 3. Compute "output links" (dictionary links). These link to the nearest
 * node that represents a complete pattern in the dictionary.
 * 4. Match a text 'T' by walking it through the automaton. At each step,
 * follow the failure/output links to report all patterns ending at
 * the current position.
 *
 * 
 *
 * Complexity:
 * - Build Time: O(L * A) where L = total length of all patterns, A = alphabet size
 * - Search Time: O(N + K) where N = text length, K = total number of matches
 *
 * How to use:
 * 1. Create `AhoCorasick ac;`
 * 2. Add all patterns: `ac.add_pattern("ab");`, `ac.add_pattern("bc");`, ...
 * 3. Build the automaton: `ac.build_automaton();`
 * 4. Search the text: `ac.search_text("abc");`
 * 5. Check the `ac.matches` map for results.
 */

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>

using namespace std;

// Using a map for children is slower but supports any alphabet
// For fixed 'a'-'z', an array `int children[26]` is faster.
const int ALPHABET_SIZE = 26; // 'a' to 'z'

struct AhoCorasick {
    struct Node {
        int children[ALPHABET_SIZE];
        int parent;
        char parent_char;
        int fail_link;      // The "failure" or "suffix" link
        int output_link;    // The "dictionary" or "exit" link
        vector<int> pattern_ids; // IDs of patterns ending here

        Node(int p = -1, char ch = '$') : parent(p), parent_char(ch), fail_link(-1), output_link(-1) {
            fill(children, children + ALPHABET_SIZE, -1);
        }
    };

    vector<Node> trie;
    vector<string> patterns;
    map<int, vector<int>> matches; // <text_index, list_of_pattern_ids>

    AhoCorasick() {
        // Initialize with the root node
        trie.emplace_back();
    }

    // Add a pattern to the trie
    void add_pattern(const string& pattern) {
        int pattern_id = patterns.size();
        patterns.push_back(pattern);
        int current_node = 0; // Start at root
        for (char ch : pattern) {
            int c = ch - 'a';
            if (trie[current_node].children[c] == -1) {
                trie[current_node].children[c] = trie.size();
                trie.emplace_back(current_node, ch);
            }
            current_node = trie[current_node].children[c];
        }
        trie[current_node].pattern_ids.push_back(pattern_id);
    }

    // Build the failure links and output links using BFS
    void build_automaton() {
        queue<int> q;
        q.push(0); // Start with root

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int c = 0; c < ALPHABET_SIZE; ++c) {
                int v = trie[u].children[c];
                if (v == -1) continue;

                q.push(v); // Add child to queue

                // Find failure link for v
                int f = trie[u].fail_link;
                while (f != -1 && trie[f].children[c] == -1) {
                    f = trie[f].fail_link;
                }
                trie[v].fail_link = (f == -1) ? 0 : trie[f].children[c];

                // Find output link for v
                int out = trie[v].fail_link;
                if (!trie[out].pattern_ids.empty()) {
                    trie[v].output_link = out;
                } else {
                    trie[v].output_link = trie[out].output_link;
                }
            }
        }
    }

    // Get the next state in the automaton
    int get_next_state(int current_state, char ch) {
        int c = ch - 'a';
        while (current_state != -1 && trie[current_state].children[c] == -1) {
            current_state = trie[current_state].fail_link;
        }
        return (current_state == -1) ? 0 : trie[current_state].children[c];
    }

    // Search for all patterns in a text
    void search_text(const string& text) {
        matches.clear();
        int current_state = 0; // Start at root

        for (int i = 0; i < text.length(); ++i) {
            current_state = get_next_state(current_state, text[i]);

            // Report all matches ending at this position
            // 1. Matches ending at this exact node
            if (!trie[current_state].pattern_ids.empty()) {
                for (int id : trie[current_state].pattern_ids) {
                    matches[i].push_back(id);
                }
            }
            // 2. Matches found by following output links
            int out = trie[current_state].output_link;
            while (out != -1) {
                if (!trie[out].pattern_ids.empty()) {
                    for (int id : trie[out].pattern_ids) {
                        matches[i].push_back(id);
                    }
                }
                out = trie[out].output_link;
            }
        }
    }
};

// --- Example Usage ---
int main() {
    AhoCorasick ac;
    ac.add_pattern("a");
    ac.add_pattern("ab");
    ac.add_pattern("bc");
    ac.add_pattern("c");
    
    ac.build_automaton();
    
    string text = "abccab";
    ac.search_text(text);
    
    cout << "Text: " << text << endl;
    cout << "Patterns found (at 0-indexed end position):" << endl;
    
    for (auto const& [index, ids] : ac.matches) {
        for (int id : ids) {
            cout << "  - At index " << index << ": '" << ac.patterns[id] << "'" << endl;
        }
    }
    // Expected Output:
    // At index 0: 'a'
    // At index 1: 'ab'
    // At index 2: 'bc'
    // At index 3: 'c'
    // At index 4: 'a'
    // At index 5: 'ab'
    
    return 0;
}