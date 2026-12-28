#include <iostream>
#include <map>
#include <queue>
#include <utility>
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

vector<int> topView(TreeNode* root) {
    vector<int> view;
    if (root == nullptr) {
        return view;
    }

    map<int, int> hdToValue;
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});

    while (!q.empty()) {
        auto current = q.front();
        q.pop();

        TreeNode* node = current.first;
        int hd = current.second;

        if (hdToValue.find(hd) == hdToValue.end()) {
            hdToValue[hd] = node->val;
        }
        if (node->left != nullptr) {
            q.push({node->left, hd - 1});
        }
        if (node->right != nullptr) {
            q.push({node->right, hd + 1});
        }
    }

    view.reserve(hdToValue.size());
    for (const auto& entry : hdToValue) {
        view.push_back(entry.second);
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
        // Sample tree: 1 -> (2, 3), 2 -> (4, 5), 3 -> (null, 6)
        values = {1, 2, 3, 4, 5, -1, 6};
        cout << "Using sample tree.\n";
    } else if (n > 0) {
        values.resize(n);
        cout << "Enter " << n << " level-order values (-1 for null): ";
        for (int i = 0; i < n; ++i) {
            cin >> values[i];
        }
    }

    TreeNode* root = buildLevelOrder(values);
    vector<int> result = topView(root);

    cout << "Top view of binary tree: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << "\n";

    freeTree(root);
    return 0;
}
