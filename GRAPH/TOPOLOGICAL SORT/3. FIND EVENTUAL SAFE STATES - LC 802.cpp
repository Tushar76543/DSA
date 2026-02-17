#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        
        int n = graph.size();
        
        vector<vector<int>> reverseGraph(n);
        vector<int> indegree(n, 0);
        
        // Build reverse graph
        for (int u = 0; u < n; u++) {
            for (int v : graph[u]) {
                reverseGraph[v].push_back(u);
                indegree[u]++;
            }
        }
        
        queue<int> q;
        
        // Push all terminal nodes (indegree 0)
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }
        
        vector<int> safe;
        
        // Kahn's algorithm
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            safe.push_back(node);
            
            for (int prev : reverseGraph[node]) {
                indegree[prev]--;
                if (indegree[prev] == 0)
                    q.push(prev);
            }
        }
        
        sort(safe.begin(), safe.end());
        return safe;
    }
};
