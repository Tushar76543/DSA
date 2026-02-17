/*
Problem: Minimum Multiplications to Reach End
Description: Given an array of multipliers and a start/end value, find the minimum number of multiplications to reach the end value using modular arithmetic (MOD 100,000).
Algorithm: Breadth-First Search (BFS) / Dijkstra (since weight is constant 1)
Time Complexity: O(100,000 * N) where N is size of multipliers array
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumMultiplications(vector<int>& arr, int start, int end) {
        
        const int MOD = 100000;
        
        if (start == end)
            return 0;
        
        // Array to store minimum steps to reach each number from 0 to 99999
        vector<int> dist(MOD, INT_MAX);
        queue<int> q;
        
        q.push(start);
        dist[start] = 0;
        
        while (!q.empty()) {
            
            int node = q.front();
            q.pop();
            
            for (int multiplier : arr) {
                
                // Result of multiplication under MOD
                int next = (1LL * node * multiplier) % MOD;
                
                // If we found a path with fewer steps
                if (dist[node] + 1 < dist[next]) {
                    
                    dist[next] = dist[node] + 1;
                    
                    if (next == end)
                        return dist[next];
                    
                    q.push(next);
                }
            }
        }
        
        return -1;
    }
};
