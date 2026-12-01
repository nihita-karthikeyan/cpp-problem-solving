class Solution {
  private:
    bool bfsCheck(int start, vector<vector<int>>& adj, vector<bool>& visited) {
        queue<pair<int, int>> q; // {current_node, parent_node}
        visited[start] = true;
        q.push({start, -1});

        while (!q.empty()) {
            int curr = q.front().first;
            int parent = q.front().second;
            q.pop();

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, curr});
                } else if (neighbor != parent) {
                    return true;
                }
            }
        }
        return false;
    }

  public:
    bool isCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (bfsCheck(i, adj, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
};
