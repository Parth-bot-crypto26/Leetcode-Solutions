class Solution {
private:
    int count = 0;

    pair<int, int> dfs(TreeNode* node) {
        if (!node) {
            return {0, 0};
        }

        auto left = dfs(node->left);
        auto right = dfs(node->right);

        int currentSum = node->val + left.first + right.first;
        int currentCount = 1 + left.second + right.second;

        if (node->val == currentSum / currentCount) {
            count++;
        }

        return {currentSum, currentCount};
    }

public:
    int averageOfSubtree(TreeNode* root) {
        dfs(root);
        return count;
    }
};