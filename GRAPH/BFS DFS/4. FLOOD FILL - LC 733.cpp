#include <vector>
using namespace std;

class Solution {
public:
    void dfs(int row, int col, int initialColor, int newColor, vector<vector<int>>& image, int n, int m) {
        if (row < 0 || row >= n || col < 0 || col >= m || image[row][col] != initialColor) {
            return;
        }

        image[row][col] = newColor;

        int delRow[] = {-1, 0, 1, 0};
        int delCol[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            dfs(row + delRow[i], col + delCol[i], initialColor, newColor, image, n, m);
        }
    }

    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int initialColor = image[sr][sc];
        if (initialColor != color) {
            int n = image.size();
            int m = image[0].size();
            dfs(sr, sc, initialColor, color, image, n, m);
        }
        return image;
    }
};
