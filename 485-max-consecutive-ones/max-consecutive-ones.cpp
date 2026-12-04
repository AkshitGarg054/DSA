class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int n = nums.size();
        int maxi = 0;
        int sum = 0;

        for(int i = 0; i < n; i++) {
            sum += nums[i];
            maxi = max(maxi, sum);
            if(nums[i] == 0) sum = 0;
        }

        return maxi;
    }
};