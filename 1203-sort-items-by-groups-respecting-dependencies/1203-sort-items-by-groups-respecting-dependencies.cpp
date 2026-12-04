class Solution {
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indegree, const vector<int>& nodes) {
        queue<int> q;
        for (int u : nodes) {
            if (indegree[u] == 0) q.push(u);
        }
        vector<int> order;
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
        return order.size() == nodes.size() ? order : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);
        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> allItems(n), allGroups(m);
        iota(allItems.begin(), allItems.end(), 0);
        iota(allGroups.begin(), allGroups.end(), 0);

        vector<int> itemOrder = topoSort(itemAdj, itemIndegree, allItems);
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree, allGroups);

        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> groupToItems(m);
        for (int item : itemOrder) {
            groupToItems[group[item]].push_back(item);
        }

        vector<int> result;
        for (int grp : groupOrder) {
            for (int item : groupToItems[grp]) {
                result.push_back(item);
            }
        }

        return result;
    }
};