#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *build(int a[], int n, int makeCircular) {
    struct Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        struct Node *x = (struct Node *)malloc(sizeof(struct Node));
        x->data = a[i]; x->next = NULL;
        if (head == NULL) head = x; else tail->next = x;
        tail = x;
    }
    if (makeCircular && tail) tail->next = head;
    return head;
}

/* Walk until NULL (not circular) or until we come back to head (circular) */
int isCircular(struct Node *head) {
    if (head == NULL) return 1;          /* empty list is treated as circular */
    struct Node *t = head->next;
    while (t != NULL && t != head) t = t->next;
    return t == head;
}

int main() {
    int a[] = {2, 4, 6, 7, 5};
    struct Node *c = build(a, 5, 1);
    struct Node *s = build(a, 5, 0);
    printf("Circular list     (2->4->6->7->5->back to 2): %s\n", isCircular(c) ? "True" : "False");
    printf("Non-circular list (2->4->6->7->5->NULL)     : %s\n", isCircular(s) ? "True" : "False");
    return 0;
}
