#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->left = n->right = NULL;
    return n;
}

struct Node *insert(struct Node *root, int v) {
    if (root == NULL) return newNode(v);
    if (v < root->data) root->left = insert(root->left, v);
    else if (v > root->data) root->right = insert(root->right, v);
    return root;
}

/* (a) Search - recursive */
struct Node *searchRec(struct Node *root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

/* (a) Search - non-recursive */
struct Node *searchIter(struct Node *root, int key) {
    while (root != NULL && root->data != key)
        root = (key < root->data) ? root->left : root->right;
    return root;
}

/* (b) Maximum: keep going right */
struct Node *findMax(struct Node *root) {
    while (root != NULL && root->right != NULL) root = root->right;
    return root;
}

/* (c) Minimum: keep going left */
struct Node *findMin(struct Node *root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

/* (d) In-order successor */
struct Node *successor(struct Node *root, int key) {
    struct Node *succ = NULL;
    while (root != NULL) {
        if (key < root->data) { succ = root; root = root->left; }
        else root = root->right;
    }
    return succ;
}

/* (e) In-order predecessor */
struct Node *predecessor(struct Node *root, int key) {
    struct Node *pred = NULL;
    while (root != NULL) {
        if (key > root->data) { pred = root; root = root->right; }
        else root = root->left;
    }
    return pred;
}

int main() {
    int a[] = {50, 30, 70, 20, 40, 60, 80};
    struct Node *root = NULL;
    for (int i = 0; i < 7; i++) root = insert(root, a[i]);
    printf("BST (in-order) built from: 50 30 70 20 40 60 80\n\n");

    printf("Search 60 (recursive)     : %s\n", searchRec(root, 60) ? "Found" : "Not found");
    printf("Search 65 (recursive)     : %s\n", searchRec(root, 65) ? "Found" : "Not found");
    printf("Search 40 (non-recursive) : %s\n", searchIter(root, 40) ? "Found" : "Not found");
    printf("Search 90 (non-recursive) : %s\n", searchIter(root, 90) ? "Found" : "Not found");
    printf("Maximum element           : %d\n", findMax(root)->data);
    printf("Minimum element           : %d\n", findMin(root)->data);

    struct Node *s = successor(root, 40), *p = predecessor(root, 40);
    printf("In-order successor of 40  : %d\n", s ? s->data : -1);
    printf("In-order predecessor of 40: %d\n", p ? p->data : -1);
    s = successor(root, 80);
    printf("In-order successor of 80  : %s\n", s ? "exists" : "None (it is the largest)");
    p = predecessor(root, 20);
    printf("In-order predecessor of 20: %s\n", p ? "exists" : "None (it is the smallest)");
    return 0;
}
