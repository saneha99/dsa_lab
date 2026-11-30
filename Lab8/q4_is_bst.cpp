#include <iostream>
#include <climits>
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

/* Every node must lie strictly between min and max inherited from its ancestors */
bool isBSTUtil(Node* root, long min, long max) {
    if (root == nullptr) return true;
    if (root->data <= min || root->data >= max) return false;
    return isBSTUtil(root->left, min, root->data) &&
           isBSTUtil(root->right, root->data, max);
}

bool isBST(Node* root) { return isBSTUtil(root, LONG_MIN, LONG_MAX); }

int main() {
    /* Valid BST:       4
                       / \
                      2   6
                     / \
                    1   3   */
    Node* t1 = newNode(4);
    t1->left = newNode(2); t1->right = newNode(6);
    t1->left->left = newNode(1); t1->left->right = newNode(3);
    cout << "Tree 1: " << (isBST(t1) ? "It is a BST" : "Not a BST") << "\n";

    /* Not a BST: 5 is in the left subtree of 4 although 5 > 4
                       4
                      / \
                     2   6
                    / \
                   1   5   */
    Node* t2 = newNode(4);
    t2->left = newNode(2); t2->right = newNode(6);
    t2->left->left = newNode(1); t2->left->right = newNode(5);
    cout << "Tree 2: " << (isBST(t2) ? "It is a BST" : "Not a BST") << "\n";
    return 0;
}
