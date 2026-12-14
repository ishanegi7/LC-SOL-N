#include <stack>

class BSTIterator {
private:
    std::stack<TreeNode*> st;
    void pushAllLeft(TreeNode* node) {
        while (node != nullptr) {
            st.push(node);
            node = node->left;
        }
    }
public:
    BSTIterator(TreeNode* root) {
        pushAllLeft(root);
    }
    int next() {
        TreeNode* curr = st.top();
        st.pop();

        if (curr->right != nullptr) {
            pushAllLeft(curr->right);
        }
        return curr->val;
    }
    bool hasNext() {
        return !st.empty();
    }
};
