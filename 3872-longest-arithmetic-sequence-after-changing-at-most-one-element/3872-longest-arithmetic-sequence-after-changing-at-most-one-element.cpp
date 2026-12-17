class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> diff(n - 1);
        for (int i = 0; i < n - 1; i++) {
            diff[i] = nums[i + 1] - nums[i];
        }

        vector<int> L(n - 1, 1), R(n - 1, 1);

        for (int i = 1; i < n - 1; i++) {
            if (diff[i] == diff[i - 1])
                L[i] = L[i - 1] + 1;
        }

        for (int i = n - 3; i >= 0; i--) {
            if (diff[i] == diff[i + 1])
                R[i] = R[i + 1] + 1;
        }

        int ans = 2;

        for (int i = 0; i < n - 1; i++) {
            ans = max(ans, L[i] + 1);
        }

        for (int k = 0; k < n; k++) {
            int left = 2, right = 2;

            if (k >= 2)
                left = L[k - 2] + 2;

            if (k + 1 < n - 1)
                right = R[k + 1] + 2;

            ans = max({ans, left, right});

            if (k > 0 && k < n - 1) {
                int delta = nums[k + 1] - nums[k - 1];

                if (delta % 2 == 0) {
                    int d = delta / 2;
                    int a = 0, b = 0;

                    if (k >= 2 && diff[k - 2] == d)
                        a = L[k - 2];

                    if (k + 1 < n - 1 && diff[k + 1] == d)
                        b = R[k + 1];

                    ans = max(ans, a + b + 3);
                }
            }
        }

        return ans;
    }
};
