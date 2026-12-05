// class Solution {
// public:
//     string resultingString(string s) {
//         int n=s.length();
//         for(int i=0;i<n;i++){
//             if(s[i]+s[i+1])
//         }
//     }
// };
class Solution {
public:
    string resultingString(string s) {
        string stk;
        for (char c : s) {
            if (!stk.empty() && (abs(stk.back() - c) == 1 || abs(stk.back() - c) == 25)) {
                stk.pop_back();
            } else {
                stk.push_back(c);
            }
        }
        return stk;
    }
};
