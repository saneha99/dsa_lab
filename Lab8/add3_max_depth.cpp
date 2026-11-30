#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node { int data; Node *left, *right; };

Node* newNode(int v) {
    Node* n = new Node;
    n->data = v; n->left = n->right = nullptr;
    return n;
}

/* Build a tree from level-order input where -1 means NULL */
Node* buildTree(int a[], int n) {
    if (n == 0 || a[0] == -1) return nullptr;
    queue<Node*> q;
    int i = 1;
    Node* root = newNode(a[0]);
    q.push(root);
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != -1) { cur->left = newNode(a[i]); q.push(cur->left); }
        i++;
        if (i < n && a[i] != -1) { cur->right = newNode(a[i]); q.push(cur->right); }
        i++;
    }
    return root;
}

int maxDepth(Node* root) {
    if (root == nullptr) return 0;
    int l = maxDepth(root->left), r = maxDepth(root->right);
    return 1 + (l > r ? l : r);
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        cout << maxDepth(buildTree(a.data(), n)) << "\n";
    }
    return 0;
}
