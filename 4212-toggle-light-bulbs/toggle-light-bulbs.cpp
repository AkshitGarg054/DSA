class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int n = bulbs.size();

        unordered_map<int, int> mp;
        for(auto &b: bulbs) mp[b] = 0; // 0 means off

        for(int i = 0; i < n; i++) {
            int b = bulbs[i];
            mp[b] = 1 - mp[b];
        }

        vector<int> ans;
        for(auto &[key, val]: mp) {
            if(val == 1) ans.push_back(key);
        }
        
        sort(ans.begin(), ans.end());
        return ans;
    }
};