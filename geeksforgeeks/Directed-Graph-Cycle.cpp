class Solution {
  private:
    // state: 0 = unvisited, 1 = visiting (in current path), 2 = visited (safe)
    bool dfs(int node, vector<vector<int>>& adj, vector<int>& state) {
        state[node] = 1; // Mark vertex as part of the active DFS path

        for (int neighbor : adj[node]) {
            if (state[neighbor] == 1) {
                // Found a back edge to an active ancestor -> cycle exists
                return true;
            }
            if (state[neighbor] == 0 && dfs(neighbor, adj, state)) {
                return true;
            }
        }

        state[node] = 2; // Backtrack: remove from active path and mark safe
        return false;
    }

  public:
    bool isCyclic(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<int> state(V, 0);

        // Check every vertex to handle disconnected components
        for (int i = 0; i < V; i++) {
            if (state[i] == 0) {
                if (dfs(i, adj, state)) {
                    return true;
                }
            }
        }

        return false;
    }
};
