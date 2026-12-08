class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();    
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        vector<long long> prefix(n, 0);

        prefix[0] = nums[0];
        for(int i = 1; i < n; i++) prefix[i] = prefix[i - 1] + nums[i];

        vector<int> ans(n, 0);
        int mini = 1e9;
        int index = -1;

        for(int i = 0; i < n; i++) {
            long long sum1 = prefix[i];
            long long avg1 = sum1 / (i + 1);
            long long sum2 = total - prefix[i];
            long long avg2 = 0;
            if(n - i -1 > 0) avg2 = sum2 / (n - i - 1);

            ans[i] = abs(avg1 - avg2);
            if(ans[i] < mini) {
                mini = ans[i];
                index = i;
            }
        } 

        return index;
    }
};