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

/* Level-order traversal: the last node of every level is visible from the right */
void rightView(Node* root) {
    if (root == nullptr) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            Node* cur = q.front(); q.pop();
            if (i == levelSize - 1) cout << cur->data << " ";
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
    }
    cout << "\n";
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        rightView(buildTree(a.data(), n));
    }
    return 0;
}
