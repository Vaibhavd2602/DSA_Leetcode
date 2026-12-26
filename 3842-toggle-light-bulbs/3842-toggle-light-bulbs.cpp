
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        
        vector<bool> arr(101, false);
        vector<int> ans;

        for (int x : bulbs) {
            arr[x] = !arr[x];
        }

        for (int i = 1; i <= 100; i++) {
            if (arr[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
