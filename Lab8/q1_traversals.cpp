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

void preorder(Node* root) {          /* Root, Left, Right */
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {           /* Left, Root, Right */
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node* root) {         /* Left, Right, Root */
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main() {
    /*        1
            /   \
           2     3
          / \   /
         4   5 6      */
    Node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->left = newNode(6);

    cout << "Pre-order : "; preorder(root);  cout << "\n";
    cout << "In-order  : "; inorder(root);   cout << "\n";
    cout << "Post-order: "; postorder(root); cout << "\n";
    return 0;
}
