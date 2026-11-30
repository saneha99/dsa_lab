#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* newNode(int v) {
    Node* n = new Node;
    n->data = v; n->left = n->right = nullptr;
    return n;
}

/* (a) Insert - duplicates are ignored */
Node* insert(Node* root, int v) {
    if (root == nullptr) return newNode(v);
    if (v < root->data) root->left = insert(root->left, v);
    else if (v > root->data) root->right = insert(root->right, v);
    else cout << v << " already exists, duplicate not inserted.\n";
    return root;
}

Node* minNode(Node* r) {
    while (r->left != nullptr) r = r->left;
    return r;
}

/* (b) Delete */
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) { cout << key << " not found.\n"; return nullptr; }
    if (key < root->data) root->left = deleteNode(root->left, key);
    else if (key > root->data) root->right = deleteNode(root->right, key);
    else {
        if (root->left == nullptr) {                 /* 0 or 1 child (right) */
            Node* t = root->right; delete root; return t;
        }
        if (root->right == nullptr) {                /* 1 child (left) */
            Node* t = root->left; delete root; return t;
        }
        Node* s = minNode(root->right);    /* 2 children: use in-order successor */
        root->data = s->data;
        root->right = deleteNode(root->right, s->data);
    }
    return root;
}

/* (c) Maximum depth (number of nodes on the longest root-to-leaf path) */
int maxDepth(Node* root) {
    if (root == nullptr) return 0;
    int l = maxDepth(root->left), r = maxDepth(root->right);
    return 1 + (l > r ? l : r);
}

/* (d) Minimum depth (number of nodes on the shortest root-to-leaf path) */
int minDepth(Node* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr) return 1 + minDepth(root->right);
    if (root->right == nullptr) return 1 + minDepth(root->left);
    int l = minDepth(root->left), r = minDepth(root->right);
    return 1 + (l < r ? l : r);
}

void inorder(Node* r) {
    if (r) { inorder(r->left); cout << r->data << " "; inorder(r->right); }
}

int main() {
    Node* root = nullptr;
    int a[] = {50, 30, 70, 20, 40, 60, 80, 10, 40};
    for (int i = 0; i < 9; i++) root = insert(root, a[i]);
    cout << "In-order     : "; inorder(root); cout << "\n";
    cout << "Max depth    : " << maxDepth(root) << "\n";
    cout << "Min depth    : " << minDepth(root) << "\n";

    root = deleteNode(root, 10); cout << "After deleting 10 (leaf)         : "; inorder(root); cout << "\n";
    root = deleteNode(root, 20); cout << "After deleting 20 (now a leaf)   : "; inorder(root); cout << "\n";
    root = deleteNode(root, 70); cout << "After deleting 70 (two children) : "; inorder(root); cout << "\n";
    root = deleteNode(root, 50); cout << "After deleting 50 (root)         : "; inorder(root); cout << "\n";
    root = deleteNode(root, 99);
    cout << "Max depth now: " << maxDepth(root) << ", Min depth now: " << minDepth(root) << "\n";
    return 0;
}
