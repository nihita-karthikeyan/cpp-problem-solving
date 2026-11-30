class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
                if (u == v) return 0;

                int n = adj.size();
                vector<int> dist(n, -1);
                queue<int> q;

                dist[u] = 0;
                q.push(u);

                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();

                    for (int neighbor : adj[curr]) {
                        if (dist[neighbor] == -1) {
                            dist[neighbor] = dist[curr] + 1;
                            if (neighbor == v) {
                                return dist[neighbor];
                            }
                            q.push(neighbor);
                        }
                    }
                }

                return -1;
            }
        };
