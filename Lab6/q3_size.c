#include <stdio.h>
#include <stdlib.h>

struct DNode { int data; struct DNode *prev, *next; };
struct CNode { int data; struct CNode *next; };

int sizeDLL(struct DNode *head) {
    int count = 0;
    while (head != NULL) { count++; head = head->next; }
    return count;
}

int sizeCLL(struct CNode *head) {
    if (head == NULL) return 0;
    int count = 0;
    struct CNode *t = head;
    do { count++; t = t->next; } while (t != head);
    return count;
}

int main() {
    int a[] = {10, 20, 30, 40, 50, 60};

    /* build Doubly Linked List */
    struct DNode *dh = NULL, *dt = NULL;
    for (int i = 0; i < 6; i++) {
        struct DNode *x = (struct DNode *)malloc(sizeof(struct DNode));
        x->data = a[i]; x->next = NULL; x->prev = dt;
        if (dt) dt->next = x; else dh = x;
        dt = x;
    }

    /* build Circular Linked List */
    struct CNode *ch = NULL, *ct = NULL;
    for (int i = 0; i < 5; i++) {
        struct CNode *x = (struct CNode *)malloc(sizeof(struct CNode));
        x->data = a[i];
        if (ch == NULL) ch = x; else ct->next = x;
        ct = x;
    }
    ct->next = ch;

    printf("Size of Doubly Linked List   : %d\n", sizeDLL(dh));
    printf("Size of Circular Linked List : %d\n", sizeCLL(ch));
    return 0;
}
