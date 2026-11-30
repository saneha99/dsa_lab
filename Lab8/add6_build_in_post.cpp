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

/* postIndex starts at the last element (the root) and moves left.
   Because we move right-to-left, the RIGHT subtree must be built first. */
Node* build(int in[], int post[], int s, int e, int& postIndex) {
    if (s > e) return nullptr;
    Node* root = newNode(post[postIndex--]);
    if (s == e) return root;
    int pos = search(in, s, e, root->data);
    root->right = build(in, post, pos + 1, e, postIndex);
    root->left  = build(in, post, s, pos - 1, postIndex);
    return root;
}

void inorder(Node* r)   { if (r) { inorder(r->left); cout << r->data << " "; inorder(r->right); } }
void preorder(Node* r)  { if (r) { cout << r->data << " "; preorder(r->left); preorder(r->right); } }
void postorder(Node* r) { if (r) { postorder(r->left); postorder(r->right); cout << r->data << " "; } }

int main() {
    int in[]   = {4, 2, 5, 1, 6, 3};
    int post[] = {4, 5, 2, 6, 3, 1};
    int idx = 5;
    Node* root = build(in, post, 0, 5, idx);
    cout << "Inorder   given: 4 2 5 1 6 3\nPostorder given: 4 5 2 6 3 1\n\n";
    cout << "Constructed tree:\n";
    cout << "Preorder : "; preorder(root);  cout << "\n";
    cout << "Inorder  : "; inorder(root);   cout << "\n";
    cout << "Postorder: "; postorder(root); cout << "\n";
    return 0;
}
