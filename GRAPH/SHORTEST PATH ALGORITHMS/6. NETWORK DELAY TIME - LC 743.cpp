/*
Problem: LeetCode 743 - Network Delay Time
Link: https://leetcode.com/problems/network-delay-time/
Description: You are given a network of n nodes, labeled from 1 to n. Find the minimum time take for all nodes to receive a signal sent from node k.
Algorithm: Dijkstra's Algorithm
Time Complexity: O(E log V)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        // Build adjacency list (1-indexed nodes)
        vector<vector<pair<int,int>>> adj(n + 1);
        for (auto &t : times) {
            adj[t[0]].push_back({t[1], t[2]});
        }

        // Min-heap: {time, node}
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<>
        > pq;

        vector<int> dist(n + 1, INT_MAX);

        dist[k] = 0;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [time, node] = pq.top();
            pq.pop();

            if(time > dist[node]) continue;

            for (auto &[nextNode, weight] : adj[node]) {
                if (time + weight < dist[nextNode]) {
                    dist[nextNode] = time + weight;
                    pq.push({dist[nextNode], nextNode});
                }
            }
        }

        // Find the maximum time among all reachable nodes
        int maxTime = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX)
                return -1; // If any node is unreachable
            maxTime = max(maxTime, dist[i]);
        }

        return maxTime;
    }
};
