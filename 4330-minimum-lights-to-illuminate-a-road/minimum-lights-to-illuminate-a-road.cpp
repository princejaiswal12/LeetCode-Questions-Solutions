class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Calculate coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int cover = 0;
        int extraRight = -1;

        for (int i = 0; i < n; i++) {
            cover += diff[i];

            // Already illuminated by an existing or additional bulb
            if (cover > 0 || i <= extraRight) {
                continue;
            }

            // Install bulb at i + 1 (or i at the last position)
            ans++;

            int pos = min(i + 1, n - 1);
            extraRight = pos + 1;
        }

        return ans;
    }
};