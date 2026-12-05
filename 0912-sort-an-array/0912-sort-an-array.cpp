class Solution {
public:
    void merge(vector<int>& nums, int left, int mid, int right) {
        vector<int> temp;
        int i = left;      // Pointer for left half
        int j = mid + 1;   // Pointer for right half

        // Compare elements from both halves and pick the smaller one
        while (i <= mid && j <= right) {
            if (nums[i] <= nums[j]) {
                temp.push_back(nums[i++]);
            } else {
                temp.push_back(nums[j++]);
            }
        }

        // Copy any remaining elements from left half
        while (i <= mid) temp.push_back(nums[i++]);

        // Copy any remaining elements from right half
        while (j <= right) temp.push_back(nums[j++]);

        // Put sorted elements back into the original array
        for (int k = left; k <= right; k++) {
            nums[k] = temp[k - left];
        }
    }

    void mergeSort(vector<int>& nums, int left, int right) {
        if (left >= right) return; // Base case: 1 element

        int mid = left + (right - left) / 2;
        mergeSort(nums, left, mid);      // Sort left half
        mergeSort(nums, mid + 1, right); // Sort right half
        merge(nums, left, mid, right);   // Merge both halves
    }

    vector<int> sortArray(vector<int>& nums) {
        mergeSort(nums, 0, nums.size() - 1);
        return nums;
    }
};
