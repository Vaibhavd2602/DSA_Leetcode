class Solution {
public:

    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (size[a] < size[b])
            swap(a, b);

        parent[b] = a;
        size[a] += size[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group indices and characters
        unordered_map<int, vector<int>> mp;

        for (int i = 0; i < n; i++) {
            mp[find(i)].push_back(i);
        }

        // Step 3: Sort characters in each component
        for (auto &it : mp) {

            vector<int>& indices = it.second;

            string chars = "";

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            // Step 4: Assign sorted characters
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
