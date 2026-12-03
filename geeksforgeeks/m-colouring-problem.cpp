class Solution {
  private:
    // Helper function to check if assigning color 'c' to 'node' is valid
    bool isSafe(int node, int c, vector<int>& color, vector<vector<int>>& adj) {
        for (int neighbor : adj[node]) {
            if (color[neighbor] == c) {
                return false;
            }
        }
        return true;
    }

    // Backtracking function to color vertices from 0 to V - 1
    bool solve(int node, int V, int m, vector<int>& color, vector<vector<int>>& adj) {
        // Base case: all vertices are successfully colored
        if (node == V) {
            return true;
        }

        // Try all colors from 1 to m
        for (int c = 1; c <= m; c++) {
            if (isSafe(node, c, color, adj)) {
                color[node] = c; // Assign color
                
                if (solve(node + 1, V, m, color, adj)) {
                    return true;
                }
                
                color[node] = 0; // Backtrack
            }
        }

        return false;
    }

  public:
    bool graphColoring(vector<vector<int>>& adj, int m) {
        int V = adj.size();
        vector<int> color(V, 0); // 0 indicates uncolored
        
        return solve(0, V, m, color, adj);
    }
};
