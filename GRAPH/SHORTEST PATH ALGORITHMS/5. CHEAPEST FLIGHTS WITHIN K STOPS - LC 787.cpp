/*
Problem: LeetCode 787 - Cheapest Flights Within K Stops
Link: https://leetcode.com/problems/cheapest-flights-within-k-stops/
Description: Find the cheapest price from src to dst with at most k stops.
Algorithm: Dijkstra Adaptation (tracking steps/stops)
Time Complexity: O(E * K)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, 
                          int src, int dst, int k) {

        // Build adjacency list
        vector<vector<pair<int,int>>> adj(n);
        for (auto &f : flights) {
            adj[f[0]].push_back({f[1], f[2]});
        }

        // Min heap: {cost, node, edgesUsed}
        // Note: Using priority_queue can be slower than simple queue for this specific problem 
        // since we are bounded by steps, but here we use a standard Dijkstra-like approach.
        priority_queue<
            tuple<int,int,int>,
            vector<tuple<int,int,int>>,
            greater<>
        > pq;

        pq.push({0, src, 0});

        // We allow at most k+1 edges
        int maxEdges = k + 1;

        // dist[node][edges] - minimum cost to reach node using 'edges' number of edges
        vector<vector<int>> dist(n, vector<int>(maxEdges + 1, INT_MAX));
        dist[src][0] = 0;

        while (!pq.empty()) {
            auto [cost, node, edgesUsed] = pq.top();
            pq.pop();

            if (node == dst)
                return cost;

            if (edgesUsed == maxEdges)
                continue;

            for (auto &[nextNode, price] : adj[node]) {

                int newCost = cost + price;

                // If this path to nextNode with edgesUsed+1 is better than previously known paths
                if (newCost < dist[nextNode][edgesUsed + 1]) {
                    dist[nextNode][edgesUsed + 1] = newCost;
                    pq.push({newCost, nextNode, edgesUsed + 1});
                }
            }
        }

        return -1;
    }
};
