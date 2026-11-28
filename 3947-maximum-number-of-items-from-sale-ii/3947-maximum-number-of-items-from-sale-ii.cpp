
class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);

        for (auto &item : items) {
            freq[item[0]]++;
        }

        vector<long long> freeCount(n);

        // Calculate eligible free items for each factor
        for (int f = 1; f <= n; f++) {
            int cnt = 0;

            for (int j = f; j <= n; j += f) {
                cnt += freq[j];
            }

            // Exclude the item itself
            freeCount[f - 1] = cnt - 1;
        }

        long long minPrice = LLONG_MAX;

        for (auto &item : items) {
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Store price and number of possible free copies
        vector<pair<long long, long long>> v;

        for (int i = 0; i < n; i++) {
            v.push_back({
                items[i][1],
                freeCount[items[i][0] - 1]
            });
        }

        sort(v.begin(), v.end());

        long long ans = 0;
        long long remaining = budget;

        // Buy double-benefit copies first
        for (auto &[price, cnt] : v) {

            if (price > 2 * minPrice)
                break;

            long long take = min(cnt, remaining / price);

            ans += 2 * take;
            remaining -= take * price;
        }

        // Buy normal copies with remaining budget
        ans += remaining / minPrice;

        return ans;
    }
};
