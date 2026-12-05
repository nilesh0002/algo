class Solution {
public:
    void merge(vector<pair<int, int>>& arr, vector<int>& counts, int left, int mid, int right) {
        vector<pair<int, int>> temp;
        int i = left;      // Pointer for left half
        int j = mid + 1;   // Pointer for right half

        // Merge in DESCENDING order
        while (i <= mid && j <= right) {
            if (arr[i].first > arr[j].first) {
                // Everything from j to right is smaller than arr[i]
                counts[arr[i].second] += (right - j + 1);
                temp.push_back(arr[i++]);
            } else {
                temp.push_back(arr[j++]);
            }
        }

        // Copy remaining elements
        while (i <= mid) temp.push_back(arr[i++]);
        while (j <= right) temp.push_back(arr[j++]);

        // Put sorted pairs back into arr
        for (int k = left; k <= right; k++) {
            arr[k] = temp[k - left];
        }
    }

    void mergeSort(vector<pair<int, int>>& arr, vector<int>& counts, int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(arr, counts, left, mid);
        mergeSort(arr, counts, mid + 1, right);
        merge(arr, counts, left, mid, right);
    }

    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> counts(n, 0);
        vector<pair<int, int>> arr;

        // Pair each number with its original index
        for (int i = 0; i < n; i++) {
            arr.push_back({nums[i], i});
        }

        mergeSort(arr, counts, 0, n - 1);
        return counts;
    }
};
