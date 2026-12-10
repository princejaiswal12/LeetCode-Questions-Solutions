class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& ope) {
        unordered_map<int,int> mp;
        int n = nums.size();
        for(int i=0;i<n;i++){
            mp[nums[i]] = i;
        }
        int m = ope.size();
        for(int i=0;i<m;i++){
            int idx = mp[ope[i][0]];
            mp.erase(ope[i][0]);
            mp[ope[i][1]] = idx;
            nums[idx] = ope[i][1];
        }
        return nums;
    }
};