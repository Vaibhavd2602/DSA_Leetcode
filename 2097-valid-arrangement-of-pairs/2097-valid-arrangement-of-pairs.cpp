class Solution {
public:
    unordered_map<int, vector<int>> adj;
    vector<int> path;

    void dfs(int node) {
        while (!adj[node].empty()) {
            int next = adj[node].back();
            adj[node].pop_back();

            dfs(next);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int, int> degree;

        // Build graph
        for (auto &p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            degree[u]++;
            degree[v]--;
        }

        // Find starting node
        int start = pairs[0][0];

        for (auto &it : degree) {
            if (it.second == 1) {
                start = it.first;
                break;
            }
        }

        // DFS
        dfs(start);

        // Reverse path
        reverse(path.begin(), path.end());

        // Build answer
        vector<vector<int>> ans;

        for (int i = 0; i < path.size() - 1; i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
