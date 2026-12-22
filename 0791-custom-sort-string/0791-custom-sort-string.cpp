class Solution {
public:
    string customSortString(string order, string s) {
        unordered_map<char, int> mp;
        for (auto& a : s) {
            mp[a]++;
        }
        string re;
        for (char c : order) {
            if (mp.find(c) != mp.end())
                re.append(mp[c], c);
            mp.erase(c);
        }
        for (auto& pair : mp) {
            re.append(pair.second, pair.first);
        }
        return re;
    }
};