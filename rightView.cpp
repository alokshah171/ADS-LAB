#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

TreeNode* buildLevelOrder(const vector<int>& values) {
    if (values.empty() || values[0] == -1) {
        return nullptr;
    }

    TreeNode* root = new TreeNode(values[0]);
    queue<TreeNode*> q;
    q.push(root);

    size_t i = 1;
    while (!q.empty() && i < values.size()) {
        TreeNode* curr = q.front();
        q.pop();

        if (values[i] != -1) {
            curr->left = new TreeNode(values[i]);
            q.push(curr->left);
        }
        ++i;

        if (i < values.size() && values[i] != -1) {
            curr->right = new TreeNode(values[i]);
            q.push(curr->right);
        }
        ++i;
    }

    return root;
}

vector<int> rightView(TreeNode* root) {
    vector<int> view;
    if (root == nullptr) {
        return view;
    }

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        size_t levelSize = q.size();
        for (size_t i = 0; i < levelSize; ++i) {
            TreeNode* node = q.front();
            q.pop();

            if (i == levelSize - 1) {
                view.push_back(node->val);
            }
            if (node->left != nullptr) {
                q.push(node->left);
            }
            if (node->right != nullptr) {
                q.push(node->right);
            }
        }
    }

    return view;
}

void freeTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Enter number of level-order entries (use -1 for null, 0 for sample tree): ";
    if (!(cin >> n)) {
        return 1;
    }

    vector<int> values;
    if (n == 0) {
        // Sample tree: 1 -> (2, 3), 2 -> (4, 5), 3 -> (null, 6), 5 -> (7, null)
        values = {1, 2, 3, 4, 5, -1, 6, -1, -1, 7};
        cout << "Using sample tree.\n";
    } else if (n > 0) {
        values.resize(n);
        cout << "Enter " << n << " level-order values (-1 for null): ";
        for (int i = 0; i < n; ++i) {
            cin >> values[i];
        }
    }

    TreeNode* root = buildLevelOrder(values);
    vector<int> result = rightView(root);

    cout << "Right view of binary tree: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << "\n";

    freeTree(root);
    return 0;
}
