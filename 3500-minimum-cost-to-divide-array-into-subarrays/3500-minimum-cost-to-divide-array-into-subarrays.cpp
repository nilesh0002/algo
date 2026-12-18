class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNum(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        // Suffix sum of cost: sufCost[i] = sum(cost[i..n-1])
        vector<long long> sufCost(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            sufCost[i] = sufCost[i + 1] + cost[i];
        }
        // dp[i] = min cost for [i..n-1] using the suffix-penalty formulation
        const long long INF = 4e18;
        vector<long long> dp(n + 1, INF);
        dp[n] = 0;
        for (int i = n - 1; i >= 0; i--) {
            for (int r = i; r < n; r++) {
                long long cur =
                    prefNum[r + 1] * (prefCost[r + 1] - prefCost[i]) +
                    1LL * k * sufCost[i];
                dp[i] = min(dp[i], cur + dp[r + 1]);
            }
        }
        return dp[0];
    }
};