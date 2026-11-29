#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev, *next;
};

struct Node *build(int a[], int n) {
    struct Node *h = NULL, *t = NULL;
    for (int i = 0; i < n; i++) {
        struct Node *x = (struct Node *)malloc(sizeof(struct Node));
        x->data = a[i]; x->next = NULL; x->prev = t;
        if (t) t->next = x; else h = x;
        t = x;
    }
    return h;
}

void printList(struct Node *h) {
    while (h) { printf("%d <-> ", h->data); h = h->next; }
    printf("NULL\n");
}

/* Reverses every group of k nodes; a last incomplete group is reversed too */
struct Node *reverseK(struct Node *head, int k) {
    struct Node *curr = head, *newHead = NULL, *next = NULL;
    int count = 0;
    while (curr != NULL && count < k) {
        next = curr->next;
        curr->next = curr->prev;      /* swap next and prev */
        curr->prev = next;
        newHead = curr;
        curr = next;
        count++;
    }
    head->next = NULL;                /* old head is now the tail of this group */
    if (next != NULL) {               /* more nodes remain: attach the next reversed group */
        head->next = reverseK(next, k);
        head->next->prev = head;
    }
    newHead->prev = NULL;
    return newHead;
}

int main() {
    int a[] = {1, 2, 3, 4, 5, 6};
    struct Node *h = build(a, 6);
    printf("Input         : "); printList(h);
    h = reverseK(h, 2);
    printf("Output (k = 2): "); printList(h);

    h = build(a, 6);
    h = reverseK(h, 4);
    printf("Output (k = 4): "); printList(h);
    return 0;
}
