#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };

Node* newNode(int v) {
    Node* n = new Node;
    n->data = v; n->left = n->right = nullptr;
    return n;
}

int search(int in[], int s, int e, int val) {
    for (int i = s; i <= e; i++) if (in[i] == val) return i;
    return -1;
}

/* preIndex moves through the preorder array: each value is the next root */
Node* build(int pre[], int in[], int s, int e, int& preIndex) {
    if (s > e) return nullptr;
    Node* root = newNode(pre[preIndex++]);
    if (s == e) return root;
    int pos = search(in, s, e, root->data);          /* split inorder at the root */
    root->left  = build(pre, in, s, pos - 1, preIndex);
    root->right = build(pre, in, pos + 1, e, preIndex);
    return root;
}

void inorder(Node* r)   { if (r) { inorder(r->left); cout << r->data << " "; inorder(r->right); } }
void preorder(Node* r)  { if (r) { cout << r->data << " "; preorder(r->left); preorder(r->right); } }
void postorder(Node* r) { if (r) { postorder(r->left); postorder(r->right); cout << r->data << " "; } }

int main() {
    int pre[] = {1, 2, 4, 5, 3, 6};
    int in[]  = {4, 2, 5, 1, 6, 3};
    int idx = 0;
    Node* root = build(pre, in, 0, 5, idx);
    cout << "Preorder  given: 1 2 4 5 3 6\nInorder   given: 4 2 5 1 6 3\n\n";
    cout << "Constructed tree:\n";
    cout << "Preorder : "; preorder(root);  cout << "\n";
    cout << "Inorder  : "; inorder(root);   cout << "\n";
    cout << "Postorder: "; postorder(root); cout << "\n";
    return 0;
}
