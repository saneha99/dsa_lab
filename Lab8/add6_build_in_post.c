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

/* postIndex starts at the last element (the root) and moves left.
   Because we move right-to-left, the RIGHT subtree must be built first. */
struct Node *build(int in[], int post[], int s, int e, int *postIndex) {
    if (s > e) return NULL;
    struct Node *root = newNode(post[(*postIndex)--]);
    if (s == e) return root;
    int pos = search(in, s, e, root->data);
    root->right = build(in, post, pos + 1, e, postIndex);
    root->left  = build(in, post, s, pos - 1, postIndex);
    return root;
}

void inorder(struct Node *r)   { if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); } }
void preorder(struct Node *r)  { if (r) { printf("%d ", r->data); preorder(r->left); preorder(r->right); } }
void postorder(struct Node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); } }

int main() {
    int in[]   = {4, 2, 5, 1, 6, 3};
    int post[] = {4, 5, 2, 6, 3, 1};
    int idx = 5;
    struct Node *root = build(in, post, 0, 5, &idx);
    printf("Inorder   given: 4 2 5 1 6 3\nPostorder given: 4 5 2 6 3 1\n\n");
    printf("Constructed tree:\n");
    printf("Preorder : "); preorder(root);  printf("\n");
    printf("Inorder  : "); inorder(root);   printf("\n");
    printf("Postorder: "); postorder(root); printf("\n");
    return 0;
}
