/*
Problem: LeetCode 1976 - Number of Ways to Arrive at Destination
Link: https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/
Description: Find the number of shortest paths from node 0 to node n-1. 
Algorithm: Dijkstra Adaptation (tracking path counts)
Time Complexity: O(E log V)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {

        const long long MOD = 1e9 + 7;

        // Adjacency list
        vector<vector<pair<int,long long>>> adj(n);
        for (auto &r : roads) {
            adj[r[0]].push_back({r[1], r[2]});
            adj[r[1]].push_back({r[0], r[2]});
        }

        // Min-heap: {distance, node}
        priority_queue<
            pair<long long,int>,
            vector<pair<long long,int>>,
            greater<>
        > pq;

        vector<long long> dist(n, LLONG_MAX);
        vector<long long> ways(n, 0);

        dist[0] = 0;
        ways[0] = 1;

        pq.push({0, 0});

        while (!pq.empty()) {
            auto [currDist, node] = pq.top();
            pq.pop();

            if (currDist > dist[node]) continue;

            for (auto &[nextNode, weight] : adj[node]) {

                long long newDist = currDist + weight;

                // Found a shorter path
                if (newDist < dist[nextNode]) {
                    dist[nextNode] = newDist;
                    ways[nextNode] = ways[node];
                    pq.push({newDist, nextNode});
                }

                // Found another shortest path of the same length
                else if (newDist == dist[nextNode]) {
                    ways[nextNode] =
                        (ways[nextNode] + ways[node]) % MOD;
                }
            }
        }

        return ways[n - 1] % MOD;
    }
};
