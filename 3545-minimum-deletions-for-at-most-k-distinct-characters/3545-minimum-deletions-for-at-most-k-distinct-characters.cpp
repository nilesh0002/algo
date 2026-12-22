class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> mp;
        for (auto& a : s) {
            mp[a]++;
        }
        vector<int> num;
        for (auto& p : mp) {
            num.push_back(p.second);
        }
        sort(num.begin(), num.end());
        int total=0;
        int d=mp.size()-k;
        for(int i=0;i<d;i++){
            total+=num[i];
        }
        return total;
    }
};