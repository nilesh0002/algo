class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<int> parent(n + 1);
        vector<int> rank(n + 1, 0);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };

        for (const auto& edge : edges) {
            int rootU = find(find, edge[0]);
            int rootV = find(find, edge[1]);
            if (rootU == rootV) {
                return edge;
            }
            if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else {
                parent[rootV] = rootU;
                ++rank[rootU];
            }
        }

        return {};
    }
};
