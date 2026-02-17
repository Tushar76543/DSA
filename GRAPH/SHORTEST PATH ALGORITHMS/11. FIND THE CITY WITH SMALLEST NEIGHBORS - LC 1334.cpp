/*
Problem: LeetCode 1334 - Find the City With the Smallest Number of Neighbors at a Threshold Distance
Link: https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/
Description: Find the city with the fewest number of reachable cities within a given distance threshold. If there's a tie, return the city with the largest index.
Algorithm: Floyd-Warshall (can also be done with N Dijkstra calls)
Time Complexity: O(N^3)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {

        const int INF = 1e9;

        // Step 1: Create and initialize distance matrix
        vector<vector<int>> dist(n, vector<int>(n, INF));

        // Distance to itself = 0
        for (int i = 0; i < n; i++)
            dist[i][i] = 0;

        // Fill weights for given edges (undirected)
        for (auto &e : edges) {
            int u = e[0], v = e[1], w = e[2];
            dist[u][v] = w;
            dist[v][u] = w;
        }

        // Step 2: Floyd-Warshall to find all-pairs shortest paths
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        // Step 3: Count reachable cities within threshold for each city
        int minReachable = n;
        int resultCity = -1;

        for (int i = 0; i < n; i++) {
            int count = 0;

            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold)
                    count++;
            }

            // Tie-break rule: If count resides in minReachable, update resultCity to current city (since i is increasing)
            if (count <= minReachable) {
                minReachable = count;
                resultCity = i;
            }
        }

        return resultCity;
    }
};
