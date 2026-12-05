class Solution {
public:
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int totalSum = accumulate(nums.begin(), nums.end(), 0);
        
        // Total sum must be evenly divisible into k subsets
        if (totalSum % k != 0) return false;
        int target = totalSum / k;

        // Sort descending to fail fast on large numbers
        sort(nums.begin(), nums.end(), greater<int>());
        if (nums[0] > target) return false;

        vector<int> buckets(k, 0);
        return backtrack(0, nums, buckets, target);
    }

private:
    bool backtrack(int idx, vector<int>& nums, vector<int>& buckets, int target) {
        if (idx == nums.size()) {
            return true;
        }

        for (int i = 0; i < buckets.size(); i++) {
            // Skip if adding nums[idx] exceeds the target subset sum
            if (buckets[i] + nums[idx] > target) continue;

            // Symmetry pruning: skip buckets that currently hold the exact same sum
            if (i > 0 && buckets[i] == buckets[i - 1]) continue;

            buckets[i] += nums[idx];
            if (backtrack(idx + 1, nums, buckets, target)) {
                return true;
            }
            buckets[i] -= nums[idx];

            // If placing in an empty bucket fails, trying any other empty bucket will also fail
            if (buckets[i] == 0) break;
        }

        return false;
    }
};
