#include <algorithm>
#include <queue>
#include <utility>

class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (root == nullptr) return 0;

        std::queue<std::pair<TreeNode*, unsigned long long>> q;
        q.push({root, 0ULL});

        unsigned long long maxWidth = 0ULL;

        while (!q.empty()) {
            int levelSize = static_cast<int>(q.size());
            unsigned long long levelMin = q.front().second;
            unsigned long long firstIdx = 0ULL;
            unsigned long long lastIdx = 0ULL;

            for (int i = 0; i < levelSize; ++i) {
                auto [curr, idx] = q.front();
                q.pop();
                unsigned long long normIdx = idx - levelMin;

                if (i == 0) firstIdx = normIdx;
                if (i == levelSize - 1) lastIdx = normIdx;

                if (curr->left != nullptr) {
                    q.push({curr->left, 2ULL * normIdx + 1ULL});
                }
                if (curr->right != nullptr) {
                    q.push({curr->right, 2ULL * normIdx + 2ULL});
                }
            }

            maxWidth = std::max(maxWidth, lastIdx - firstIdx + 1ULL);
        }

        return static_cast<int>(maxWidth);
    }
};
