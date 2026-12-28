class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int active = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];

            if (active == 0) {
                ans++;

                // Place additional bulb at i + 1
                int pos = min(n - 1, i + 1);

                int l = max(0, pos - 1);
                int r = min(n - 1, pos + 1);

                diff[l]++;
                diff[r + 1]--;

                active++;
            }
        }

        return ans;
    }
};