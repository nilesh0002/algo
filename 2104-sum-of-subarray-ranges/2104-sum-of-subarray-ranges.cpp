class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        // Sum of (max - min) = (Sum of all maxes) - (Sum of all mins)
        return sumSubarrayMax(nums, n) - sumSubarrayMin(nums, n);
    }

private:
    long long sumSubarrayMin(const vector<int>& nums, int n) {
        vector<int> left(n), right(n);
        stack<int> s;

        // 1. Find previous smaller element (strictly smaller or equal on left)
        for (int i = 0; i < n; ++i) {
            while (!s.empty() && nums[s.top()] >= nums[i]) {
                s.pop();
            }
            left[i] = s.empty() ? -1 : s.top();
            s.push(i);
        }

        while (!s.empty()) s.pop();

        // 2. Find next smaller element (strictly smaller on right to avoid duplicates)
        for (int i = n - 1; i >= 0; --i) {
            while (!s.empty() && nums[s.top()] > nums[i]) {
                s.pop();
            }
            right[i] = s.empty() ? n : s.top();
            s.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; ++i) {
            long long count = (long long)(i - left[i]) * (right[i] - i);
            total += nums[i] * count;
        }
        return total;
    }

    long long sumSubarrayMax(const vector<int>& nums, int n) {
        vector<int> left(n), right(n);
        stack<int> s;

        // 1. Find previous greater element
        for (int i = 0; i < n; ++i) {
            while (!s.empty() && nums[s.top()] <= nums[i]) {
                s.pop();
            }
            left[i] = s.empty() ? -1 : s.top();
            s.push(i);
        }

        while (!s.empty()) s.pop();

        // 2. Find next greater element
        for (int i = n - 1; i >= 0; --i) {
            while (!s.empty() && nums[s.top()] < nums[i]) {
                s.pop();
            }
            right[i] = s.empty() ? n : s.top();
            s.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; ++i) {
            long long count = (long long)(i - left[i]) * (right[i] - i);
            total += nums[i] * count;
        }
        return total;
    }
};