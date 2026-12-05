class Solution {
public:
    string shortestPalindrome(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        string combined = s + "#" + rev;
        int n = combined.size();
        vector<int> lps(n, 0);

        for (int i = 1, len = 0; i < n; ) {
            if (combined[i] == combined[len]) {
                lps[i++] = ++len;
            } else if (len > 0) {
                len = lps[len - 1];
            } else {
                lps[i++] = 0;
            }
        }

        int palLen = lps[n - 1];
        string toAdd = rev.substr(0, s.size() - palLen);
        return toAdd + s;
    }
};
