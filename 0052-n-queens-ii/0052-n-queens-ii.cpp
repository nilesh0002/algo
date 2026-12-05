class Solution {
public:
    int totalNQueens(int n) {
        return backtrack(0, n, 0, 0, 0);
    }

private:
    int backtrack(int row, int n, int cols, int diag1, int diag2) {
        if (row == n) return 1;

        int count = 0;
        // Bitmask of all safe positions in the current row
        int availablePositions = ((1 << n) - 1) & ~(cols | diag1 | diag2);

        while (availablePositions != 0) {
            // Isolate the rightmost safe bit
            int pos = availablePositions & -availablePositions;
            // Clear that bit from available positions
            availablePositions &= (availablePositions - 1);

            count += backtrack(
                row + 1,
                n,
                cols | pos,
                (diag1 | pos) << 1,
                (diag2 | pos) >> 1
            );
        }

        return count;
    }
};
