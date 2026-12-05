class Solution {
public:
    int minimumXORSum(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> memo(1 << n, -1);
        return solve(0, 0, nums1, nums2, memo);
    }

private:
    int solve(int idx, int mask, vector<int>& nums1, vector<int>& nums2, vector<int>& memo) {
        int n = nums1.size();
        if (idx == n) return 0;
        if (memo[mask] != -1) return memo[mask];

        int minSum = INT_MAX;
        for (int j = 0; j < n; j++) {
            // Check if the j-th element of nums2 is unused
            if ((mask & (1 << j)) == 0) {
                int currentXOR = nums1[idx] ^ nums2[j];
                int nextSum = solve(idx + 1, mask | (1 << j), nums1, nums2, memo);
                minSum = min(minSum, currentXOR + nextSum);
            }
        }

        return memo[mask] = minSum;
    }
};

