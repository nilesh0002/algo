// class Solution {
// public:
//     int longestSubarray(vector<int>& nums) {
//         int n = nums.size();
//         int prevsubarr = 0;
//         int i = 0;
//         int result = 1;

//         //{1,2,3}
//         // i=0
//         while (i < n) {
//             int j = i;
//             while (j + 1 < n && nums[j] <= nums[j + 1])
//                 j++;
//             int len = j - 1 + 1;

//             // case-1 increase by +1
//             result = max(result, min(len + 1));
//             // case-2 merging
//             if (i >= 2) {
//                 bool changeleft = (nums[i - 2] <= nums[i]);

//                 bool changecurr = (i + 1 < n) && (nums[i = 1] <= nums[i +
//                 1]);

//                 if (changeleft || changercurr) {
//                     result = max(result, prevsubarr + len);
//                 }
//             }
//             prevsubarry = len;
//             i + j + 1;
//         }
//         return result;
//     }
// };

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;

        int prevsubarr = 0;
        int i = 0;
        int result = 1;

        while (i < n) {
            int j = i;

            while (j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            int len = j - i + 1;

            // Case 1: Increase by replacing one element
            result = max(result, min(n, len + 1));

            // Case 2: Merging previous and current subarray
            if (i > 0) {
                bool changeleft =
                    (i == 1 || nums[i - 2] <= nums[i]);

                bool changecurr =
                    (i + 1 == n || nums[i - 1] <= nums[i + 1]);

                if (changeleft || changecurr) {
                    result = max(result, prevsubarr + len);
                }
            }

            prevsubarr = len;
            i = j + 1;
        }

        return min(result, n);
    }
};

