#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev, *next;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->prev = n->next = NULL;
    return n;
}

/* In a correct DLL, node->next->prev must be node. Fix any pointer that breaks this. */
void correctPointer(struct Node *head) {
    struct Node *t = head;
    if (head != NULL) head->prev = NULL;
    while (t != NULL) {
        if (t->next != NULL && t->next->prev != t)
            t->next->prev = t;
        t = t->next;
    }
}

void printForward(struct Node *h) {
    while (h) { printf("%d ", h->data); h = h->next; }
    printf("\n");
}

void printBackward(struct Node *h) {
    while (h->next) h = h->next;
    while (h) { printf("%d ", h->data); h = h->prev; }
    printf("\n");
}

int main() {
    struct Node *n1 = newNode(1), *n2 = newNode(2), *n3 = newNode(3);
    n1->next = n2; n2->prev = n1;
    n2->next = n3;
    n3->prev = n1;                   /* WRONG: random pointer, should point to n2 */

    printf("Before: node 3's prev points to %d (wrong)\n", n3->prev->data);
    correctPointer(n1);
    printf("After : node 3's prev points to %d (correct)\n", n3->prev->data);
    printf("Forward  traversal: "); printForward(n1);
    printf("Backward traversal: "); printBackward(n1);
    return 0;
}
