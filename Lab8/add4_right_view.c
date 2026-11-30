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

/* Level-order traversal: the last node of every level is visible from the right */
void rightView(struct Node *root) {
    if (root == NULL) return;
    struct Node *q[1000];
    int front = 0, rear = 0;
    q[rear++] = root;
    while (front < rear) {
        int levelSize = rear - front;
        for (int i = 0; i < levelSize; i++) {
            struct Node *cur = q[front++];
            if (i == levelSize - 1) printf("%d ", cur->data);
            if (cur->left)  q[rear++] = cur->left;
            if (cur->right) q[rear++] = cur->right;
        }
    }
    printf("\n");
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int a[n];
        for (int i = 0; i < n; i++) scanf("%d", &a[i]);
        rightView(buildTree(a, n));
    }
    return 0;
}
