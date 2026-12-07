class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n=nums.size();
        int r_sum=0;
        int m_sum=nums[0];
        for(int i=0;i<n;i++){
            r_sum+=nums[i];
            if(r_sum>m_sum){
                m_sum=r_sum;
            }
            if(r_sum<0){
                r_sum=0;
            }
        }
        return m_sum;
    }
};