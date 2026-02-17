/*
Problem: Bellman-Ford Algorithm
Description: Find the shortest path from a source to all other vertices. Unlike Dijkstra, this handles negative weights and can detect negative cycles.
Algorithm: Edge Relaxation (Repeated V-1 times)
Time Complexity: O(V * E)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Function to implement Bellman Ford
    // V: number of vertices, edges: vector of vectors {u, v, wt}, src: source vertex
    vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) {

        // Use 1e8 as replacement for INF to avoid overflow when adding weights
        vector<int> dist(V, 1e8);
        dist[src] = 0;

        // Relax all edges V-1 times
        for (int i = 0; i < V - 1; i++) {
            for (auto &e : edges) {
                int u = e[0];
                int v = e[1];
                int wt = e[2];

                if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                }
            }
        }

        // Final step: one more relaxation to check for negative cycles
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];
            int wt = e[2];

            if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                // If we can still relax, a negative cycle exists
                return {-1}; 
            }
        }

        return dist;
    }
};
