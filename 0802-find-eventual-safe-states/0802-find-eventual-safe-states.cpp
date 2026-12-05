class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        // 0: unvisited, 1: visiting (in current recursion stack), 2: safe
        vector<int> state(n, 0);
        vector<int> safeNodes;

        for (int i = 0; i < n; i++) {
            if (isSafe(i, graph, state)) {
                safeNodes.push_back(i);
            }
        }

        return safeNodes;
    }

private:
    bool isSafe(int node, vector<vector<int>>& graph, vector<int>& state) {
        // If already visited, return true only if it was marked safe (2)
        if (state[node] != 0) {
            return state[node] == 2;
        }

        // Mark current node as visiting to catch cycles
        state[node] = 1;

        for (int neighbor : graph[node]) {
            if (!isSafe(neighbor, graph, state)) {
                return false; // Cycle found or leads to an unsafe node
            }
        }

        // All outgoing paths are safe
        state[node] = 2;
        return true;
    }
};
