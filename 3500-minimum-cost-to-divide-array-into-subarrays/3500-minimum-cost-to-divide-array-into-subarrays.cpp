class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefN(n + 1, 0);
        vector<long long> prefC(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }

        long long totalCost = prefC[n];

        vector<long long> dp(n + 1, LLONG_MAX);

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {

            for (int j = 0; j < i; j++) {

                long long subCost = prefC[i] - prefC[j];

                long long curr = dp[j] +
                    prefN[i] * subCost;

                if (j > 0) {
                    curr += 1LL * k * (totalCost - prefC[j]);
                }

                dp[i] = min(dp[i], curr);
            }
        }

        return dp[n] + 1LL * k * totalCost;
    }
};