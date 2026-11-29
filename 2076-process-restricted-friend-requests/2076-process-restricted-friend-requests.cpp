class Solution {

    private:
    vector<int> parent;

    int find(int i) {
        if (parent[i] != i) {
            parent[i] = find(parent[i]);
        }
        return parent[i];
    }
public: 
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
       
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // Initializes parent[i] = i

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int root_u = find(req[0]);
            int root_v = find(req[1]);

            if (root_u == root_v) {
                result.push_back(true);
                continue;
            }

            bool can_merge = true;
            for (const auto& res : restrictions) {
                int root_x = find(res[0]);
                int root_y = find(res[1]);

                if ((root_x == root_u && root_y == root_v) || 
                    (root_x == root_v && root_y == root_u)) {
                    can_merge = false;
                    break;
                }
            }

            if (can_merge) {
                parent[root_u] = root_v;
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};
