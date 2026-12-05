class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }
        return mergeSort(prefix, 0, n, lower, upper);
    }

private:
    int mergeSort(vector<long long>& prefix, int low, int high, int lower, int upper) {
        if (low >= high) return 0;

        int mid = low + (high - low) / 2;
        int count = mergeSort(prefix, low, mid, lower, upper) + 
                    mergeSort(prefix, mid + 1, high, lower, upper);

        // Count valid range sums across the two sorted halves
        int j = mid + 1, k = mid + 1;
        for (int i = low; i <= mid; i++) {
            while (j <= high && prefix[j] - prefix[i] < lower) {
                j++;
            }
            while (k <= high && prefix[k] - prefix[i] <= upper) {
                k++;
            }
            count += (k - j);
        }

        // Standard merge step
        vector<long long> temp;
        int left = low, right = mid + 1;
        while (left <= mid && right <= high) {
            if (prefix[left] <= prefix[right]) {
                temp.push_back(prefix[left++]);
            } else {
                temp.push_back(prefix[right++]);
            }
        }
        while (left <= mid) temp.push_back(prefix[left++]);
        while (right <= high) temp.push_back(prefix[right++]);

        for (int i = low; i <= high; i++) {
            prefix[i] = temp[i - low];
        }

        return count;
    }
};
