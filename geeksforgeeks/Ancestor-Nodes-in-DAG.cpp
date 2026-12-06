class Solution {
  private:
    void dfs(int ancestor, int curr, vector<vector<int>>& adj, vector<bool>& vis, vector<vector<int>>& ans) {
        for (int nextNode : adj[curr]) {
            if (!vis[nextNode]) {
                vis[nextNode] = true;
                ans[nextNode].push_back(ancestor);
                dfs(ancestor, nextNode, adj, vis, ans);
            }
        }
    }

  public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<vector<int>> ans(V);

        for (int i = 0; i < V; i++) {
            vector<bool> vis(V, false);
            dfs(i, i, adj, vis, ans);
        }

        return ans;
    }
};
