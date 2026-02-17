#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    // Check if the cell is within bounds and has a fresh orange
    bool isvalid(int i, int j, int n, int m, vector<vector<int>>& grid) {
        if (i >= 0 && i < n && j >= 0 && j < m && grid[i][j] == 1) {
            return true;
        }
        return false;
    }

    int orangesRotting(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        int fresh = 0;
        int time = 0;
        queue<pair<int, int>> q;

        // Step 1: Count fresh oranges and enqueue rotten ones
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } 
                else if (grid[i][j] == 1) {
                    fresh++;
                }
            }
        }

        // If no fresh oranges exist
        if (fresh == 0) return 0;

        // Step 2: BFS traversal
        while (!q.empty()) {
            int size_q = q.size();
            int temp = 0;

            while (size_q--) {
                auto p = q.front();
                q.pop();

                int x1 = p.first;
                int y1 = p.second;

                int ax[4] = {1, -1, 0, 0};
                int ay[4] = {0, 0, 1, -1};

                for (int k = 0; k < 4; k++) {
                    int x = x1 + ax[k];
                    int y = y1 + ay[k];

                    if (isvalid(x, y, n, m, grid)) {
                        grid[x][y] = 2;   // rot the orange
                        fresh--;
                        temp++;
                        q.push({x, y});
                    }
                }
            }

            // Increment time only if some orange rotted
            if (temp > 0) time++;
        }

        // Step 3: Check if any fresh orange remains
        if (fresh > 0) return -1;

        return time;
    }
};
