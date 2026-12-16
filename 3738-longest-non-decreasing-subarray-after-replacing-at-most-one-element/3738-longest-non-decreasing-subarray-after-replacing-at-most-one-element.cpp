
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);

        // Prefix
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Suffix
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);
        }

        // Replace one element
        for (int i = 0; i < n; i++) {

            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i < n - 1) ? right[i + 1] : 0;

            // Both sides can be connected
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, l + 1 + r);
            }
            else {
                ans = max(ans, l + 1);
                ans = max(ans, r + 1);
            }
        }

        return min(ans, n);
    }
};
