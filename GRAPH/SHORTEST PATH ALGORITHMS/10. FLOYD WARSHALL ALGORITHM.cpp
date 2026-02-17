/*
Problem: Floyd-Warshall Algorithm
Description: Find the shortest path between every pair of vertices in a weighted graph.
Algorithm: Dynamic Programming based approach (All-Pairs Shortest Path)
Time Complexity: O(V^3)
Space Complexity: O(V^2) (using distance matrix)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void floydWarshall(vector<vector<int>>& dist) {

        int n = dist.size();

        // dist[i][j] is the weight of the edge from i to j. 
        // If there's no edge, dist[i][j] = 1e8 (or INF).
        // dist[i][i] = 0.

        for (int k = 0; k < n; k++) { // k is the intermediate node
            for (int i = 0; i < n; i++) { // i is the source node
                for (int j = 0; j < n; j++) { // j is the destination node

                    // If nodes i or j are not connected to k, skip
                    if (dist[i][k] == 1e8 || dist[k][j] == 1e8)
                        continue;

                    // Relax the path dist[i][j] using intermediate node k
                    dist[i][j] = min(
                        dist[i][j],
                        dist[i][k] + dist[k][j]
                    );
                }
            }
        }
        
        // Check for negative cycles: If dist[i][i] < 0 for any i, a negative cycle exists.
    }
};
