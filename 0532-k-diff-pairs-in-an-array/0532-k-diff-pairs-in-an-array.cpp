class Solution {
public:
    int findPairs(vector<int>& nums, int k) {
        unordered_map<int,int>mp;
        for(auto& a:nums){
            mp[a]++;
            
        }
        int cnt=0;
        for(auto& entry:mp){
            if(k>0&&mp.count(entry.first+k)){
                cnt++;
            }else if(k==0 && entry.second>1)
                cnt++;

        }
        return cnt;
    }
};