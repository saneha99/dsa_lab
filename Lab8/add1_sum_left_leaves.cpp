#include <iostream>
#include <queue>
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

int sumLeftLeaves(Node* root) {
    if (root == nullptr) return 0;
    int sum = 0;
    if (root->left != nullptr && root->left->left == nullptr && root->left->right == nullptr)
        sum += root->left->data;                 /* left child that is a leaf */
    return sum + sumLeftLeaves(root->left) + sumLeftLeaves(root->right);
}

int main() {
    int a[] = {3, 9, 20, -1, -1, 15, 7};       /* [3,9,20,null,null,15,7] */
    Node* root = buildTree(a, 7);
    cout << "Input : root = [3,9,20,null,null,15,7]\n";
    cout << "Output: " << sumLeftLeaves(root) << "\n";
    return 0;
}
