#include <stdio.h>
#include <stdlib.h>

struct Node { int data; struct Node *left, *right; };

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->left = n->right = NULL;
    return n;
}

/* Build a tree from level-order input where -1 means NULL */
struct Node *buildTree(int a[], int n) {
    if (n == 0 || a[0] == -1) return NULL;
    struct Node **q = (struct Node **)malloc(n * sizeof(struct Node *));
    int front = 0, rear = 0, i = 1;
    struct Node *root = newNode(a[0]);
    q[rear++] = root;
    while (front < rear && i < n) {
        struct Node *cur = q[front++];
        if (i < n && a[i] != -1) { cur->left = newNode(a[i]); q[rear++] = cur->left; }
        i++;
        if (i < n && a[i] != -1) { cur->right = newNode(a[i]); q[rear++] = cur->right; }
        i++;
    }
    free(q);
    return root;
}

int sumLeftLeaves(struct Node *root) {
    if (root == NULL) return 0;
    int sum = 0;
    if (root->left != NULL && root->left->left == NULL && root->left->right == NULL)
        sum += root->left->data;                 /* left child that is a leaf */
    return sum + sumLeftLeaves(root->left) + sumLeftLeaves(root->right);
}

int main() {
    int a[] = {3, 9, 20, -1, -1, 15, 7};       /* [3,9,20,null,null,15,7] */
    struct Node *root = buildTree(a, 7);
    printf("Input : root = [3,9,20,null,null,15,7]\n");
    printf("Output: %d\n", sumLeftLeaves(root));
    return 0;
}
