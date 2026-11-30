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

int search(int in[], int s, int e, int val) {
    for (int i = s; i <= e; i++) if (in[i] == val) return i;
    return -1;
}

/* preIndex moves through the preorder array: each value is the next root */
struct Node *build(int pre[], int in[], int s, int e, int *preIndex) {
    if (s > e) return NULL;
    struct Node *root = newNode(pre[(*preIndex)++]);
    if (s == e) return root;
    int pos = search(in, s, e, root->data);          /* split inorder at the root */
    root->left  = build(pre, in, s, pos - 1, preIndex);
    root->right = build(pre, in, pos + 1, e, preIndex);
    return root;
}

void inorder(struct Node *r)   { if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); } }
void preorder(struct Node *r)  { if (r) { printf("%d ", r->data); preorder(r->left); preorder(r->right); } }
void postorder(struct Node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); } }

int main() {
    int pre[] = {1, 2, 4, 5, 3, 6};
    int in[]  = {4, 2, 5, 1, 6, 3};
    int idx = 0;
    struct Node *root = build(pre, in, 0, 5, &idx);
    printf("Preorder  given: 1 2 4 5 3 6\nInorder   given: 4 2 5 1 6 3\n\n");
    printf("Constructed tree:\n");
    printf("Preorder : "); preorder(root);  printf("\n");
    printf("Inorder  : "); inorder(root);   printf("\n");
    printf("Postorder: "); postorder(root); printf("\n");
    return 0;
}
