class Solution {
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
        string word = "";
        int count = 0;
    };

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode* root = new TrieNode();
        for (const string& w : words) {
            TrieNode* curr = root;
            for (char c : w) {
                int idx = c - 'a';
                if (!curr->children[idx]) {
                    curr->children[idx] = new TrieNode();
                }
                curr = curr->children[idx];
                ++curr->count;
            }
            curr->word = w;
        }

        int rows = board.size();
        int cols = board[0].size();
        vector<string> res;

        auto dfs = [&](auto& self, int r, int c, TrieNode* node) -> int {
            char ch = board[r][c];
            TrieNode* nextNode = node->children[ch - 'a'];
            if (!nextNode || nextNode->count == 0) {
                return 0;
            }

            int found = 0;
            if (!nextNode->word.empty()) {
                res.push_back(nextNode->word);
                nextNode->word = "";
                ++found;
            }

            board[r][c] = '#';
            int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
            for (auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc] != '#') {
                    found += self(self, nr, nc, nextNode);
                }
            }
            board[r][c] = ch;

            nextNode->count -= found;
            return found;
        };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                dfs(dfs, r, c, root);
            }
        }

        return res;
    }
};
