class Solution {
public:
    bool makesquare(vector<int>& matchsticks) {
        int totalSum = accumulate(matchsticks.begin(), matchsticks.end(), 0);
        
        // A square requires 4 equal sides
        if (totalSum % 4 != 0) return false;
        int target = totalSum / 4;

        // Sort descending to fail fast on overly long matchsticks
        sort(matchsticks.begin(), matchsticks.end(), greater<int>());
        if (matchsticks[0] > target) return false;

        vector<int> sides(4, 0);
        return backtrack(0, matchsticks, sides, target);
    }

private:
    bool backtrack(int idx, vector<int>& matchsticks, vector<int>& sides, int target) {
        if (idx == matchsticks.size()) {
            return true;
        }

        for (int i = 0; i < 4; i++) {
            // Skip if adding this matchstick exceeds the side target
            if (sides[i] + matchsticks[idx] > target) continue;

            // Symmetry pruning: skip sides that currently have the exact same length
            if (i > 0 && sides[i] == sides[i - 1]) continue;

            sides[i] += matchsticks[idx];
            if (backtrack(idx + 1, matchsticks, sides, target)) {
                return true;
            }
            sides[i] -= matchsticks[idx];

            // If placing in an empty side fails, placing in any other empty side will also fail
            if (sides[i] == 0) break;
        }

        return false;
    }
};
