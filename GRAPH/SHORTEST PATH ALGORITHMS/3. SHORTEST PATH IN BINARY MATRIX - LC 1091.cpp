/*
Problem: LeetCode 1091 - Shortest Path in Binary Matrix
Link: https://leetcode.com/problems/shortest-path-in-binary-matrix/
Description: Find the shortest clear path in an n x n binary matrix from (0,0) to (n-1,n-1).
Algorithm: Breadth-First Search (BFS) on Grid
Time Complexity: O(N^2)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isvalid(int i,int j,int n,vector<vector<int>>& grid){
        if(i>=0 && i<n && j>=0 && j<n && grid[i][j] == 0){
            return true;
        }
        return false;
    }

    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if(grid[0][0]==1 || grid[n-1][n-1]==1) return -1;

        queue<pair<int,int>> q;
        q.push({0,0});
        grid[0][0] = 1; // Mark as visited and store distance

        while(!q.empty()){
            int size_q = q.size();

            while(size_q--){
                pair<int,int> p = q.front();
                q.pop();
                int x1 = p.first;
                int y1 = p.second;

                // Check all 8 possible directions
                int ax[8] = {1,-1,0,0,1,1,-1,-1};
                int ay[8] = {0,0,1,-1,1,-1,1,-1};

                for(int i=0;i<8;i++){
                    int x = x1 + ax[i];
                    int y = y1 + ay[i];

                    if(isvalid(x,y,n,grid)){
                        grid[x][y] = grid[x1][y1] + 1;
                        q.push({x,y});
                    }
                }
            }
        }

        // If destination grid[n-1][n-1] is still 1 (if starting was 1), something is wrong. 
        // But we initialized grid[0][0]=1. So we check if it ever reached destination.
        return grid[n-1][n-1] == 0 ? -1 : grid[n-1][n-1];
    }
};
