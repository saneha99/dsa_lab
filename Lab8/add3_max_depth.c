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

int maxDepth(struct Node *root) {
    if (root == NULL) return 0;
    int l = maxDepth(root->left), r = maxDepth(root->right);
    return 1 + (l > r ? l : r);
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int a[n];
        for (int i = 0; i < n; i++) scanf("%d", &a[i]);
        printf("%d\n", maxDepth(buildTree(a, n)));
    }
    return 0;
}
