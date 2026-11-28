class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int mx = 0;
        long long mn = LLONG_MAX;

        vector<int> cnt(n + 1, 0);

        for (auto &x : items) {
            cnt[x[0]]++;
            mx = max(mx, x[0]);
            mn = min(mn, (long long)x[1]);
        }

        // Count items whose factors are multiples of f
        vector<int> gain(mx + 1, 0);

        for (int f = 1; f <= mx; f++) {
            for (int j = f; j <= mx; j += f) {
                gain[f] += cnt[j];
            }

            if (gain[f] > 0) {
                gain[f]--;
            }
        }

        // Group special copies by price
        map<int, long long> mp;

        for (auto &x : items) {
            int f = x[0];
            int p = x[1];

            if (gain[f] > 0 && p < 2 * mn) {
                mp[p] += gain[f];
            }
        }

        long long ans = 0;
        long long rem = budget;

        // Buy special copies in increasing price order
        for (auto &[p, c] : mp) {
            long long take = min(c, rem / p);

            ans += 2 * take;
            rem -= take * p;
        }

        // Buy normal copies using remaining budget
        ans += rem / mn;

        return (int)ans;
    }
};