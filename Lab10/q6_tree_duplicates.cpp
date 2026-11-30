#include <iostream>
#include <unordered_set>
using namespace std;

struct TNode {
    int data;
    TNode *left, *right;
    TNode(int v) : data(v), left(nullptr), right(nullptr) {}
};

bool hasDuplicate(TNode *root, unordered_set<int> &seen) {
    if (root == nullptr) return false;
    if (seen.count(root->data)) return true;             /* value already seen */
    seen.insert(root->data);
    return hasDuplicate(root->left, seen) || hasDuplicate(root->right, seen);
}

int main() {
    /*      1
           / \
          2   3
         / \
        4   2     <- 2 repeats   */
    TNode *r = new TNode(1);
    r->left = new TNode(2); r->right = new TNode(3);
    r->left->left = new TNode(4); r->left->right = new TNode(2);
    unordered_set<int> seen1;
    cout << "Tree 1: " << (hasDuplicate(r, seen1) ? "Duplicates Found" : "No Duplicates") << "\n";

    r->left->right->data = 5;
    unordered_set<int> seen2;
    cout << "Tree 2 (the repeated 2 changed to 5): " << (hasDuplicate(r, seen2) ? "Duplicates Found" : "No Duplicates") << "\n";
    return 0;
}
