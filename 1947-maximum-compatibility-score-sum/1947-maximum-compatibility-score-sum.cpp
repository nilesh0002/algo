class Solution {
public:
    int maxCompatibilitySum(vector<vector<int>>& students, vector<vector<int>>& mentors) {
        int m = students.size();
        int n = students[0].size();
        
        // Precompute compatibility score between every student i and mentor j
        vector<vector<int>> score(m, vector<int>(m, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                for (int k = 0; k < n; k++) {
                    if (students[i][k] == mentors[j][k]) {
                        score[i][j]++;
                    }
                }
            }
        }
        
        vector<bool> used(m, false);
        return backtrack(0, m, score, used);
    }

private:
    int backtrack(int studentIdx, int m, vector<vector<int>>& score, vector<bool>& used) {
        if (studentIdx == m) return 0;
        
        int maxScore = 0;
        for (int mentorIdx = 0; mentorIdx < m; mentorIdx++) {
            if (!used[mentorIdx]) {
                used[mentorIdx] = true;
                maxScore = max(maxScore, score[studentIdx][mentorIdx] + 
                                         backtrack(studentIdx + 1, m, score, used));
                used[mentorIdx] = false;
            }
        }
        return maxScore;
    }
};
