
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        vector<vector<bool>> can(128, vector<bool>(128, false));

        // Direct mappings only
        for (auto &m : mappings) {
            can[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible substring
        for (int i = 0; i <= n - m; i++) {

            bool match = true;

            for (int j = 0; j < m; j++) {

                if (sub[j] != s[i + j] &&
                    !can[sub[j]][s[i + j]]) {

                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};
