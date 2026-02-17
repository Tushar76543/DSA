#include <vector>
using namespace std;

class Solution {
public:
    void dfs(int curr, vector<vector<int>>& isConnected, vector<bool>& visited) {
        visited[curr] = true;

        // Look at all possible cities to see if they are neighbors
        for (int neighbor = 0; neighbor < isConnected.size(); neighbor++) {
            // If there is a connection AND we haven't visited them yet
            if (isConnected[curr][neighbor] == 1 && !visited[neighbor]) {
                dfs(neighbor, isConnected, visited);
            }
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        int provinces = 0;
        vector<bool> visited(n, false);

        for (int i = 0; i < n; i++) {
            // If city 'i' is not visited, it's the start of a new province
            if (!visited[i]) {
                provinces++;
                dfs(i, isConnected, visited);
            }
        }

        return provinces;
    }
};
