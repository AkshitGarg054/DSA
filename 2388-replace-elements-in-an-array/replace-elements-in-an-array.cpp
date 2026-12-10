class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = operations.size();

        unordered_map<int, int> mp;
        for(int i = 0; i < nums.size(); i++) {
            int val = nums[i];
            mp[val] = i;
        }

        for(int i = 0; i < n; i++) {
            int ele = operations[i][0];
            int replace = operations[i][1];
            int index = mp[ele];

            nums[index] = replace;

            mp.erase(ele); 
            mp[replace] = index; // update map after replacement
        }

        return nums;
    }
};