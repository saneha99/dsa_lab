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

/* Returns all BSTs using values lo..hi. count receives how many trees were built. */
struct Node **generate(int lo, int hi, int *count) {
    if (lo > hi) {                               /* empty tree */
        struct Node **res = (struct Node **)malloc(sizeof(struct Node *));
        res[0] = NULL;
        *count = 1;
        return res;
    }
    int cap = 1000, total = 0;
    struct Node **res = (struct Node **)malloc(cap * sizeof(struct Node *));
    for (int root = lo; root <= hi; root++) {    /* try every value as the root */
        int lc, rc;
        struct Node **L = generate(lo, root - 1, &lc);
        struct Node **R = generate(root + 1, hi, &rc);
        for (int i = 0; i < lc; i++)
            for (int j = 0; j < rc; j++) {
                struct Node *r = newNode(root);
                r->left = L[i];
                r->right = R[j];
                res[total++] = r;
            }
        free(L); free(R);
    }
    *count = total;
    return res;
}

/* Print a tree in level order with "null" for missing children (LeetCode style) */
void printTree(struct Node *root) {
    struct Node *q[200];
    int front = 0, rear = 0, last = 0, vals[200], isNull[200], m = 0;
    q[rear++] = root;
    while (front < rear) {
        struct Node *cur = q[front++];
        if (cur == NULL) { isNull[m] = 1; vals[m++] = 0; continue; }
        isNull[m] = 0; vals[m] = cur->data; last = m; m++;
        q[rear++] = cur->left;
        q[rear++] = cur->right;
    }
    printf("[");
    for (int i = 0; i <= last; i++) {            /* drop trailing nulls */
        if (isNull[i]) printf("null"); else printf("%d", vals[i]);
        if (i < last) printf(",");
    }
    printf("]");
}

int main() {
    int tests[] = {3, 1};
    for (int t = 0; t < 2; t++) {
        int n = tests[t], count;
        struct Node **trees = generate(1, n, &count);
        printf("Input: n = %d\nOutput: [", n);
        for (int i = 0; i < count; i++) {
            printTree(trees[i]);
            if (i < count - 1) printf(",");
        }
        printf("]\nTotal unique BSTs: %d\n\n", count);
    }
    return 0;
}
