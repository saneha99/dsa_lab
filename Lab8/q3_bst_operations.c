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

/* (a) Insert - duplicates are ignored */
struct Node *insert(struct Node *root, int v) {
    if (root == NULL) return newNode(v);
    if (v < root->data) root->left = insert(root->left, v);
    else if (v > root->data) root->right = insert(root->right, v);
    else printf("%d already exists, duplicate not inserted.\n", v);
    return root;
}

struct Node *minNode(struct Node *r) {
    while (r->left != NULL) r = r->left;
    return r;
}

/* (b) Delete */
struct Node *deleteNode(struct Node *root, int key) {
    if (root == NULL) { printf("%d not found.\n", key); return NULL; }
    if (key < root->data) root->left = deleteNode(root->left, key);
    else if (key > root->data) root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL) {                 /* 0 or 1 child (right) */
            struct Node *t = root->right; free(root); return t;
        }
        if (root->right == NULL) {                /* 1 child (left) */
            struct Node *t = root->left; free(root); return t;
        }
        struct Node *s = minNode(root->right);    /* 2 children: use in-order successor */
        root->data = s->data;
        root->right = deleteNode(root->right, s->data);
    }
    return root;
}

/* (c) Maximum depth (number of nodes on the longest root-to-leaf path) */
int maxDepth(struct Node *root) {
    if (root == NULL) return 0;
    int l = maxDepth(root->left), r = maxDepth(root->right);
    return 1 + (l > r ? l : r);
}

/* (d) Minimum depth (number of nodes on the shortest root-to-leaf path) */
int minDepth(struct Node *root) {
    if (root == NULL) return 0;
    if (root->left == NULL) return 1 + minDepth(root->right);
    if (root->right == NULL) return 1 + minDepth(root->left);
    int l = minDepth(root->left), r = minDepth(root->right);
    return 1 + (l < r ? l : r);
}

void inorder(struct Node *r) {
    if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); }
}

int main() {
    struct Node *root = NULL;
    int a[] = {50, 30, 70, 20, 40, 60, 80, 10, 40};
    for (int i = 0; i < 9; i++) root = insert(root, a[i]);
    printf("In-order     : "); inorder(root); printf("\n");
    printf("Max depth    : %d\n", maxDepth(root));
    printf("Min depth    : %d\n", minDepth(root));

    root = deleteNode(root, 10); printf("After deleting 10 (leaf)         : "); inorder(root); printf("\n");
    root = deleteNode(root, 20); printf("After deleting 20 (now a leaf)   : "); inorder(root); printf("\n");
    root = deleteNode(root, 70); printf("After deleting 70 (two children) : "); inorder(root); printf("\n");
    root = deleteNode(root, 50); printf("After deleting 50 (root)         : "); inorder(root); printf("\n");
    root = deleteNode(root, 99);
    printf("Max depth now: %d, Min depth now: %d\n", maxDepth(root), minDepth(root));
    return 0;
}
