#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {}; // Cycle detected
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(nextGroupId);
        vector<int> groupIndegree(nextGroupId, 0);

        for (int v = 0; v < n; ++v) {
            for (int u : beforeItems[v]) {
                // u must come before v
                itemAdj[u].push_back(v);
                itemIndegree[v]++;

                if (group[u] != group[v]) {
                    groupAdj[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        vector<int> sortedItems = topoSort(n, itemAdj, itemIndegree);
        if (sortedItems.empty()) return {};

        vector<int> sortedGroups = topoSort(nextGroupId, groupAdj, groupIndegree);
        if (sortedGroups.empty()) return {};

        unordered_map<int, vector<int>> itemsInGroup;
        itemsInGroup.reserve(n);
        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
