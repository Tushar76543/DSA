/*
Problem: LeetCode 1631 - Path With Minimum Effort
Link: https://leetcode.com/problems/path-with-minimum-effort/
Description: Find a path from (0,0) to (n-1,m-1) such that the maximum absolute difference between adjacent cells of the path is minimized.
Algorithm: Dijkstra-like BFS with Priority Queue
Time Complexity: O(E log V) where E = 4*N*M and V = N*M
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        
        int n = heights.size();
        int m = heights[0].size();
        
        // Min heap: {effort, row, col}
        priority_queue<
            vector<int>,
            vector<vector<int>>,
            greater<vector<int>>
        > pq;
        
        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        
        // Start from (0,0)
        pq.push({0, 0, 0});
        dist[0][0] = 0;
        
        int directions[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
        
        while(!pq.empty()) {
            auto top = pq.top();
            pq.pop();
            
            int effort = top[0];
            int r = top[1];
            int c = top[2];
            
            // If already found a better path to this node, skip
            if(effort > dist[r][c]) continue;

            // If reached destination
            if(r == n-1 && c == m-1)
                return effort;
            
            for(auto &dir : directions) {
                int nr = r + dir[0];
                int nc = c + dir[1];
                
                if(nr >= 0 && nc >= 0 && nr < n && nc < m) {
                    
                    // The effort for the next cell is the max of current path's effort 
                    // and the difference between current and next cell
                    int newEffort = max(
                        effort,
                        abs(heights[r][c] - heights[nr][nc])
                    );
                    
                    if(newEffort < dist[nr][nc]) {
                        dist[nr][nc] = newEffort;
                        pq.push({newEffort, nr, nc});
                    }
                }
            }
        }
        
        return 0; // fallback
    }
};
