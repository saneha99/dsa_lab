#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->left = n->right = NULL;
    return n;
}

/* Every node must lie strictly between min and max inherited from its ancestors */
int isBSTUtil(struct Node *root, long min, long max) {
    if (root == NULL) return 1;
    if (root->data <= min || root->data >= max) return 0;
    return isBSTUtil(root->left, min, root->data) &&
           isBSTUtil(root->right, root->data, max);
}

int isBST(struct Node *root) { return isBSTUtil(root, LONG_MIN, LONG_MAX); }

int main() {
    /* Valid BST:       4
                       / \
                      2   6
                     / \
                    1   3   */
    struct Node *t1 = newNode(4);
    t1->left = newNode(2); t1->right = newNode(6);
    t1->left->left = newNode(1); t1->left->right = newNode(3);
    printf("Tree 1: %s\n", isBST(t1) ? "It is a BST" : "Not a BST");

    /* Not a BST: 5 is in the left subtree of 4 although 5 > 4
                       4
                      / \
                     2   6
                    / \
                   1   5   */
    struct Node *t2 = newNode(4);
    t2->left = newNode(2); t2->right = newNode(6);
    t2->left->left = newNode(1); t2->left->right = newNode(5);
    printf("Tree 2: %s\n", isBST(t2) ? "It is a BST" : "Not a BST");
    return 0;
}
