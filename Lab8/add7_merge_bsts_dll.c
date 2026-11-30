#include <stdio.h>
#include <stdlib.h>

/* For the tree, left = previous and right = next once converted to a list */
struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->left = n->right = NULL;
    return n;
}

/* Convert BST to a sorted doubly linked list (in-order), using the same nodes */
void toDLL(struct Node *root, struct Node **head, struct Node **tail) {
    if (root == NULL) return;
    toDLL(root->left, head, tail);
    if (*tail == NULL) *head = root;
    else { (*tail)->right = root; root->left = *tail; }
    *tail = root;
    toDLL(root->right, head, tail);
}

/* Merge two sorted doubly linked lists */
struct Node *mergeLists(struct Node *a, struct Node *b) {
    struct Node dummy = {0, NULL, NULL}, *t = &dummy;
    while (a && b) {
        if (a->data <= b->data) { t->right = a; a->left = t; a = a->right; }
        else                    { t->right = b; b->left = t; b = b->right; }
        t = t->right;
    }
    struct Node *rest = a ? a : b;
    if (rest) { t->right = rest; rest->left = t; }
    struct Node *head = dummy.right;
    if (head) head->left = NULL;
    return head;
}

int main() {
    /*   T1:   20              T2:   50
            /    \                  /  \
          10      30               5    70
                 /   \
               25    100                      */
    struct Node *t1 = newNode(20);
    t1->left = newNode(10); t1->right = newNode(30);
    t1->right->left = newNode(25); t1->right->right = newNode(100);

    struct Node *t2 = newNode(50);
    t2->left = newNode(5); t2->right = newNode(70);

    struct Node *h1 = NULL, *tl1 = NULL, *h2 = NULL, *tl2 = NULL;
    toDLL(t1, &h1, &tl1);
    toDLL(t2, &h2, &tl2);
    struct Node *head = mergeLists(h1, h2);

    printf("Output: ");
    for (struct Node *t = head; t != NULL; t = t->right) printf("%d <-> ", t->data);
    printf("null\n");
    return 0;
}
