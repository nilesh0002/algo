class Solution {
public:
    int dp[41][41][2005]; // -1: unvisited, 0: false, 1: true

    bool possiblyEquals(string s1, string s2) {
        memset(dp, -1, sizeof(dp));
        return dfs(s1, s2, 0, 0, 0);
    }

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n = s1.size(), m = s2.size();
        if (i == n && j == m) return diff == 0;

        int idx = diff + 1000;
        if (idx < 0 || idx >= 2005) return false;
        if (dp[i][j][idx] != -1) return dp[i][j][idx];

        bool ans = false;

        // 1. Parse digits from s1 (adds to diff)
        if (i < n && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n && k < i + 3 && isdigit(s1[k]); k++) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    ans = true;
                    break;
                }
            }
        }
        // 2. Parse digits from s2 (subtracts from diff)
        else if (j < m && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < m && k < j + 3 && isdigit(s2[k]); k++) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    ans = true;
                    break;
                }
            }
        }
        // 3. Match characters / consume remaining diff
        else {
            if (diff == 0) {
                if (i < n && j < m && s1[i] == s2[j]) {
                    ans = dfs(s1, s2, i + 1, j + 1, 0);
                }
            } else if (diff > 0) {
                if (j < m) {
                    ans = dfs(s1, s2, i, j + 1, diff - 1);
                }
            } else { // diff < 0
                if (i < n) {
                    ans = dfs(s1, s2, i + 1, j, diff + 1);
                }
            }
        }

        return dp[i][j][idx] = ans ? 1 : 0;
    }
};