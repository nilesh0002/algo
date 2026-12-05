class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int maxArea = 0;

        auto dfs = [&](auto& self, int r, int c) -> int {
            if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == 0) {
                return 0;
            }
            grid[r][c] = 0;
            return 1 + self(self, r + 1, c) + self(self, r - 1, c) + self(self, r, c + 1) + self(self, r, c - 1);
        };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 1) {
                    maxArea = max(maxArea, dfs(dfs, r, c));
                }
            }
        }

        return maxArea;
    }
};
