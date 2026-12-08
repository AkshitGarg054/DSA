class Solution {
public:
    int dp[302][302];

    int solve(int i, int j, vector<int> &nums) {
        if(i > j) return 0;
        if(dp[i][j] != -1) return dp[i][j];

        long long maxi = INT_MIN;

        for(int k = i; k <= j; k++) {
            long long cost = 1LL * nums[i - 1] * nums[k] * nums[j + 1];
            long long coins = cost + solve(i, k - 1, nums) + solve(k + 1, j, nums);
            maxi = max(maxi, coins);
        }

        return dp[i][j] = maxi;
    }

    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.push_back(1);
        nums.insert(nums.begin(), 1);

        memset(dp, -1, sizeof(dp));
        int ans = solve(1, nums.size() - 2, nums);
        return ans;
    }
};