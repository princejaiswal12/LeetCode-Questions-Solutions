class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int,int> m;
        int n = bulbs.size();
        for(int i=0;i<n;i++){
            m[bulbs[i]]++;
        }
        vector<int> ans;
        for(auto a:m){
            if(a.second%2!=0) ans.push_back(a.first);
        }
        sort(ans.begin(),ans.end());
        return ans;
    }
};