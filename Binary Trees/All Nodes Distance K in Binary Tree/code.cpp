#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
private:
    TreeNode* buildParentMap(TreeNode* root,
                             std::unordered_map<TreeNode*, TreeNode*>& parentMap,
                             int targetVal) {
        if (root == nullptr) return nullptr;

        TreeNode* targetNode = nullptr;
        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();

            if (curr->val == targetVal) {
                targetNode = curr;
            }

            if (curr->left != nullptr) {
                parentMap[curr->left] = curr;
                q.push(curr->left);
            }
            if (curr->right != nullptr) {
                parentMap[curr->right] = curr;
                q.push(curr->right);
            }
        }

        return targetNode;
    }

public:
    std::vector<int> distanceK(TreeNode* root, int target, int k) {
        if (root == nullptr) return {};

        std::unordered_map<TreeNode*, TreeNode*> parentMap;
        TreeNode* targetNode = buildParentMap(root, parentMap, target);

        if (targetNode == nullptr) return {};
        if (k == 0) return {targetNode->val};

        std::queue<TreeNode*> q;
        std::unordered_set<TreeNode*> visited;

        q.push(targetNode);
        visited.insert(targetNode);

        int dist = 0;

        while (!q.empty()) {
            int levelSize = static_cast<int>(q.size());

            if (dist == k) {
                std::vector<int> ans;
                ans.reserve(levelSize);
                while (!q.empty()) {
                    ans.push_back(q.front()->val);
                    q.pop();
                }
                return ans;
            }

            for (int i = 0; i < levelSize; ++i) {
                TreeNode* curr = q.front();
                q.pop();

                if (curr->left != nullptr && visited.find(curr->left) == visited.end()) {
                    visited.insert(curr->left);
                    q.push(curr->left);
                }
                if (curr->right != nullptr && visited.find(curr->right) == visited.end()) {
                    visited.insert(curr->right);
                    q.push(curr->right);
                }
                auto it = parentMap.find(curr);
                if (it != parentMap.end() && visited.find(it->second) == visited.end()) {
                    visited.insert(it->second);
                    q.push(it->second);
                }
            }

            ++dist;
        }

        return {};
    }
};
