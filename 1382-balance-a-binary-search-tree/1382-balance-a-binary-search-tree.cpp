/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* balanceBST(TreeNode* root) {
        vector<TreeNode*> sortedNodes;
        inorder(root, sortedNodes);
        return buildBalancedTree(sortedNodes, 0, sortedNodes.size() - 1);
    }

private:
    void inorder(TreeNode* node, vector<TreeNode*>& sortedNodes) {
        if (node == nullptr) return;
        inorder(node->left, sortedNodes);
        sortedNodes.push_back(node);
        inorder(node->right, sortedNodes);
    }

    TreeNode* buildBalancedTree(vector<TreeNode*>& sortedNodes, int left, int right) {
        if (left > right) return nullptr;

        int mid = left + (right - left) / 2;
        TreeNode* root = sortedNodes[mid];

        root->left = buildBalancedTree(sortedNodes, left, mid - 1);
        root->right = buildBalancedTree(sortedNodes, mid + 1, right);

        return root;
    }
};
