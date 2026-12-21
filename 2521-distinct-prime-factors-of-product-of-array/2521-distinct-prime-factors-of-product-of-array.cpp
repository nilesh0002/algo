class Solution {
public:
    int distinctPrimeFactors(vector<int>& nums) {
        int n = nums.size();
        set<int> s;
        for (int i = 0; i < n; i++) {
            int tmp = nums[i];
            for (int j = 2; j * j <= tmp; j++) {
                if (tmp % j == 0)
                    s.insert(j);
                while (tmp % j == 0) {
                    tmp /= j;
                }
            }
            if (tmp > 1)
                s.insert(tmp);
        }
        return s.size();
    }
};