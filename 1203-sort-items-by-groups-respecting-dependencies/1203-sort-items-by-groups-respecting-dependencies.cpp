class Solution {
public:

    vector<int> topoSort(
        int total,
        vector<vector<int>>& adj,
        vector<int>& indegree,
        vector<int>& nodes
    ) {
        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> ans;

        while (!q.empty()) {

            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {

                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (ans.size() != nodes.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to -1 items

        for (int i = 0; i < n; i++) {

            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create graphs

        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Store items belonging to each group

        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 4: Build dependencies

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Same group dependency

                if (group[prev] == group[i]) {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }

                // Different group dependency

                else {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 5: Topological sort on groups

        vector<int> allGroups;

        for (int i = 0; i < m; i++) {
            allGroups.push_back(i);
        }

        vector<int> sortedGroups = topoSort(
            m, groupGraph, groupIndegree, allGroups
        );

        if (sortedGroups.size() != m) {
            return {};
        }

        // Step 6: Topological sort inside each group

        vector<int> result;

        for (int g : sortedGroups) {

            vector<int> sortedItems = topoSort(
                n, itemGraph, itemIndegree, groupItems[g]
            );

            if (sortedItems.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : sortedItems) {
                result.push_back(item);
            }
        }

        return result;
    }
};
