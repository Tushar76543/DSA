/*
Problem: Dijkstra's Algorithm
Description: Given a weighted graph and a source vertex, find the shortest path from the source to all other vertices.
Algorithm: Priority Queue (Min-Heap) based BFS
Time Complexity: O(E log V)
Note: Does not work for graphs with negative weights.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Function to find the shortest distance of all the vertices from the source vertex S.
    vector<int> dijkstra(int V, vector<vector<int>> adj[], int S) {

        // Min-heap: {distance, node}
        priority_queue<pair<int,int>, 
                       vector<pair<int,int>>, 
                       greater<pair<int,int>>> pq;

        vector<int> dist(V, INT_MAX);

        // Source node
        dist[S] = 0;
        pq.push({0, S});

        while(!pq.empty()) {
            int d = pq.top().first;
            int node = pq.top().second;
            pq.pop();

            // Optimization: If the popped distance is greater than the recorded distance, skip it
            if(d > dist[node]) continue;

            for(auto it : adj[node]) {
                int adjNode = it[0];
                int weight = it[1];

                if(d + weight < dist[adjNode]) {
                    dist[adjNode] = d + weight;
                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};
