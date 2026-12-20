class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {

        int n = nums.size();

        long long sumMax = 0;
        long long sumMin = 0;

        // Calculate contribution as maximum
        for (int i = 0; i < n; i++) {

            int left = i + 1;
            int right = n - i;

            for (int j = i - 1; j >= 0; j--) {
                if (nums[j] > nums[i]) {
                    left = i - j;
                    break;
                }
            }

            for (int j = i + 1; j < n; j++) {
                if (nums[j] >= nums[i]) {
                    right = j - i;
                    break;
                }
            }

            sumMax += 1LL * nums[i] * left * right;
        }

        // Calculate contribution as minimum
        for (int i = 0; i < n; i++) {

            int left = i + 1;
            int right = n - i;

            for (int j = i - 1; j >= 0; j--) {
                if (nums[j] < nums[i]) {
                    left = i - j;
                    break;
                }
            }

            for (int j = i + 1; j < n; j++) {
                if (nums[j] <= nums[i]) {
                    right = j - i;
                    break;
                }
            }

            sumMin += 1LL * nums[i] * left * right;
        }

        return sumMax - sumMin;
    }
};
