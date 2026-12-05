class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        int rows[9] = {0}, cols[9] = {0}, boxes[9] = {0};
        vector<pair<int, int>> emptyCells;

        // Initialize bitmasks for pre-filled digits and collect empty cells
        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') {
                    emptyCells.push_back({r, c});
                } else {
                    int mask = 1 << (board[r][c] - '1');
                    int boxIdx = (r / 3) * 3 + (c / 3);
                    rows[r] |= mask;
                    cols[c] |= mask;
                    boxes[boxIdx] |= mask;
                }
            }
        }

        backtrack(0, board, emptyCells, rows, cols, boxes);
    }

private:
    bool backtrack(int idx, vector<vector<char>>& board,
                   vector<pair<int, int>>& emptyCells,
                   int rows[], int cols[], int boxes[]) {
        if (idx == emptyCells.size()) return true;

        int r = emptyCells[idx].first;
        int c = emptyCells[idx].second;
        int boxIdx = (r / 3) * 3 + (c / 3);

        // Combine masks to see all digits already used in row, col, or box
        int used = rows[r] | cols[c] | boxes[boxIdx];

        for (int d = 0; d < 9; d++) {
            int mask = 1 << d;
            if ((used & mask) == 0) {
                // Place digit and update masks
                board[r][c] = '1' + d;
                rows[r] |= mask;
                cols[c] |= mask;
                boxes[boxIdx] |= mask;

                if (backtrack(idx + 1, board, emptyCells, rows, cols, boxes)) {
                    return true;
                }

                // Backtrack: remove digit and clear bitmasks
                board[r][c] = '.';
                rows[r] &= ~mask;
                cols[c] &= ~mask;
                boxes[boxIdx] &= ~mask;
            }
        }

        return false;
    }
};
