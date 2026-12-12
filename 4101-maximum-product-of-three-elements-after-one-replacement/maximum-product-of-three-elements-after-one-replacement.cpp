
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int n = nums.size();

        long long x = 1LL * nums[0] * nums[1];
        long long y = 1LL * nums[n - 1] * nums[n - 2];
        long long z = 1LL * nums[0] * nums[n-1];

        return 100000LL * max({abs(x), abs(y),abs(z)});
    }
};
