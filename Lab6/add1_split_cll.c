#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *build(int a[], int n) {
    struct Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        struct Node *x = (struct Node *)malloc(sizeof(struct Node));
        x->data = a[i];
        if (head == NULL) head = x; else tail->next = x;
        tail = x;
    }
    tail->next = head;
    return head;
}

void printCircular(struct Node *head) {
    if (head == NULL) return;
    struct Node *t = head;
    do {
        printf("%d", t->data);
        t = t->next;
        if (t != head) printf("->");
    } while (t != head);
}

void splitList(struct Node *head, struct Node **head1, struct Node **head2) {
    struct Node *slow = head, *fast = head;
    if (head == NULL) return;
    /* fast moves 2 steps, slow moves 1: slow ends at the last node of the first half */
    while (fast->next != head && fast->next->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }
    if (fast->next->next == head) fast = fast->next;   /* even count: fast to last node */
    *head1 = head;
    if (head->next != head) *head2 = slow->next;
    fast->next = slow->next;     /* close second half */
    slow->next = head;           /* close first half */
    if (head->next == head && *head2 == NULL) { /* single node */ }
}

int main() {
    int a[] = {10, 4, 9};
    struct Node *head = build(a, 3), *h1 = NULL, *h2 = NULL;
    printf("Input : 10->4->9\n");
    splitList(head, &h1, &h2);
    printf("Output: "); printCircular(h1);
    printf(" , ");      printCircular(h2);
    printf("\n");

    int b[] = {1, 2, 3, 4, 5, 6};
    head = build(b, 6); h1 = h2 = NULL;
    printf("Input : 1->2->3->4->5->6\n");
    splitList(head, &h1, &h2);
    printf("Output: "); printCircular(h1);
    printf(" , ");      printCircular(h2);
    printf("\n");
    return 0;
}
