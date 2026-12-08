
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        long long totalSum = 0;

        for (int num : nums) {
            totalSum += num;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;

        int ans = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {

            leftSum += nums[i];

            long long leftAvg = leftSum / (i + 1);

            long long rightSum = totalSum - leftSum;

            long long rightAvg = (i == n - 1)
                ? 0
                : rightSum / (n - i - 1);

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};
