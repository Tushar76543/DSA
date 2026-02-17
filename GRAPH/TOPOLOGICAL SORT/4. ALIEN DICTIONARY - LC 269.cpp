#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class Solution {
public:
    string alienOrder(vector<string>& words) {
        unordered_map<char, unordered_set<char>> adj;
        unordered_map<char, int> indegree;

        // Initialize indegree with all unique characters
        for (auto& word : words) {
            for (char c : word) {
                indegree[c] = 0;
            }
        }

        // Build graph by comparing adjacent words
        for (int i = 0; i < words.size() - 1; i++) {
            string w1 = words[i], w2 = words[i + 1];
            int len = min(w1.size(), w2.size());

            // Invalid case: prefix issue
            if (w1.size() > w2.size() && w1.substr(0, len) == w2.substr(0, len)) {
                return "";
            }

            for (int j = 0; j < len; j++) {
                if (w1[j] != w2[j]) {
                    if (!adj[w1[j]].count(w2[j])) {
                        adj[w1[j]].insert(w2[j]);
                        indegree[w2[j]]++;
                    }
                    break; // only first difference matters
                }
            }
        }

        // Topological Sort (BFS)
        queue<char> q;
        for (auto& [c, deg] : indegree) {
            if (deg == 0) q.push(c);
        }

        string order;
        while (!q.empty()) {
            char c = q.front(); q.pop();
            order.push_back(c);

            for (char nei : adj[c]) {
                indegree[nei]--;
                if (indegree[nei] == 0) q.push(nei);
            }
        }

        if (order.size() < indegree.size()) return "";
        return order;
    }
};
