class Solution {
  public:
    bool isBipartite(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<int> color(V, -1); // -1 means uncolored

        for (int i = 0; i < V; i++) {
            if (color[i] == -1) {
                queue<int> q;
                q.push(i);
                color[i] = 0;

                while (!q.empty()) {
                    int u = q.front();
                    q.pop();

                    for (int v : adj[u]) {
                        if (color[v] == -1) {
                            color[v] = 1 - color[u]; // Assign opposite color
                            q.push(v);
                        } else if (color[v] == color[u]) {
                            return false; // Same color neighbors = not bipartite
                        }
                    }
                }
            }
        }
        return true;
    }
};
