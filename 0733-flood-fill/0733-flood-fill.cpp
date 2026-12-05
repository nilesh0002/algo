class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int startColor = image[sr][sc];
        if (startColor == color) {
            return image;
        }

        int rows = image.size();
        int cols = image[0].size();

        auto dfs = [&](auto& self, int r, int c) -> void {
            if (r < 0 || r >= rows || c < 0 || c >= cols || image[r][c] != startColor) {
                return;
            }
            image[r][c] = color;
            self(self, r + 1, c);
            self(self, r - 1, c);
            self(self, r, c + 1);
            self(self, r, c - 1);
        };

        dfs(dfs, sr, sc);
        return image;
    }
};
