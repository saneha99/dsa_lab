#include <iostream>
using namespace std;

/* For the tree, left = previous and right = next once converted to a list */
struct Node {
    int data;
    Node *left, *right;
};

Node* newNode(int v) {
    Node* n = new Node;
    n->data = v; n->left = n->right = nullptr;
    return n;
}

/* Convert BST to a sorted doubly linked list (in-order), using the same nodes */
void toDLL(Node* root, Node*& head, Node*& tail) {
    if (root == nullptr) return;
    toDLL(root->left, head, tail);
    if (tail == nullptr) head = root;
    else { tail->right = root; root->left = tail; }
    tail = root;
    toDLL(root->right, head, tail);
}

/* Merge two sorted doubly linked lists */
Node* mergeLists(Node* a, Node* b) {
    Node dummy = {0, nullptr, nullptr}, *t = &dummy;
    while (a && b) {
        if (a->data <= b->data) { t->right = a; a->left = t; a = a->right; }
        else                    { t->right = b; b->left = t; b = b->right; }
        t = t->right;
    }
    Node* rest = a ? a : b;
    if (rest) { t->right = rest; rest->left = t; }
    Node* head = dummy.right;
    if (head) head->left = nullptr;
    return head;
}

int main() {
    /*   T1:   20              T2:   50
            /    \                  /  \
          10      30               5    70
                 /   \
               25    100                      */
    Node* t1 = newNode(20);
    t1->left = newNode(10); t1->right = newNode(30);
    t1->right->left = newNode(25); t1->right->right = newNode(100);

    Node* t2 = newNode(50);
    t2->left = newNode(5); t2->right = newNode(70);

    Node *h1 = nullptr, *tl1 = nullptr, *h2 = nullptr, *tl2 = nullptr;
    toDLL(t1, h1, tl1);
    toDLL(t2, h2, tl2);
    Node* head = mergeLists(h1, h2);

    cout << "Output: ";
    for (Node* t = head; t != nullptr; t = t->right) cout << t->data << " <-> ";
    cout << "null\n";
    return 0;
}
