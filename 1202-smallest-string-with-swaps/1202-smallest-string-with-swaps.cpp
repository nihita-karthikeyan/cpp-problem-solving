class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, 
             vector<int>& indices, string& chars, string& s) {
        visited[node] = true;
        indices.push_back(node);
        chars.push_back(s[node]);

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited, indices, chars, s);
            }
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> adj(n);

        // 1. Build the graph of swappable indices
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            adj[p[1]].push_back(p[0]);
        }

        vector<bool> visited(n, false);

        // 2. Find each connected component and sort its characters
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> indices;
                string chars = "";

                dfs(i, adj, visited, indices, chars, s);

                sort(indices.begin(), indices.end());
                sort(chars.begin(), chars.end());

                for (int k = 0; k < indices.size(); k++) {
                    s[indices[k]] = chars[k];
                }
            }
        }

        return s;
    }
};
