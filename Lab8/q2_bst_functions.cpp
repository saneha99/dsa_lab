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

Node* insert(Node* root, int v) {
    if (root == nullptr) return newNode(v);
    if (v < root->data) root->left = insert(root->left, v);
    else if (v > root->data) root->right = insert(root->right, v);
    return root;
}

/* (a) Search - recursive */
Node* searchRec(Node* root, int key) {
    if (root == nullptr || root->data == key) return root;
    if (key < root->data) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

/* (a) Search - non-recursive */
Node* searchIter(Node* root, int key) {
    while (root != nullptr && root->data != key)
        root = (key < root->data) ? root->left : root->right;
    return root;
}

/* (b) Maximum: keep going right */
Node* findMax(Node* root) {
    while (root != nullptr && root->right != nullptr) root = root->right;
    return root;
}

/* (c) Minimum: keep going left */
Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr) root = root->left;
    return root;
}

/* (d) In-order successor */
Node* successor(Node* root, int key) {
    Node* succ = nullptr;
    while (root != nullptr) {
        if (key < root->data) { succ = root; root = root->left; }
        else root = root->right;
    }
    return succ;
}

/* (e) In-order predecessor */
Node* predecessor(Node* root, int key) {
    Node* pred = nullptr;
    while (root != nullptr) {
        if (key > root->data) { pred = root; root = root->right; }
        else root = root->left;
    }
    return pred;
}

int main() {
    int a[] = {50, 30, 70, 20, 40, 60, 80};
    Node* root = nullptr;
    for (int i = 0; i < 7; i++) root = insert(root, a[i]);
    cout << "BST (in-order) built from: 50 30 70 20 40 60 80\n\n";

    cout << "Search 60 (recursive)     : " << (searchRec(root, 60) ? "Found" : "Not found") << "\n";
    cout << "Search 65 (recursive)     : " << (searchRec(root, 65) ? "Found" : "Not found") << "\n";
    cout << "Search 40 (non-recursive) : " << (searchIter(root, 40) ? "Found" : "Not found") << "\n";
    cout << "Search 90 (non-recursive) : " << (searchIter(root, 90) ? "Found" : "Not found") << "\n";
    cout << "Maximum element           : " << findMax(root)->data << "\n";
    cout << "Minimum element           : " << findMin(root)->data << "\n";

    Node *s = successor(root, 40), *p = predecessor(root, 40);
    cout << "In-order successor of 40  : " << (s ? s->data : -1) << "\n";
    cout << "In-order predecessor of 40: " << (p ? p->data : -1) << "\n";
    s = successor(root, 80);
    cout << "In-order successor of 80  : " << (s ? "exists" : "None (it is the largest)") << "\n";
    p = predecessor(root, 20);
    cout << "In-order predecessor of 20: " << (p ? "exists" : "None (it is the smallest)") << "\n";
    return 0;
}
