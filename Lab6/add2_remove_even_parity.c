#include <stdio.h>
#include <stdlib.h>

struct DNode { int data; struct DNode *prev, *next; };
struct CNode { int data; struct CNode *next; };

/* parity = number of 1 bits; "even parity" means the count of 1s is even */
int evenParity(int n) {
    int c = 0;
    while (n) { c += n & 1; n >>= 1; }
    return c % 2 == 0;
}

/* ---------- Circular singly linked list ---------- */
struct CNode *buildC(int a[], int n) {
    struct CNode *h = NULL, *t = NULL;
    for (int i = 0; i < n; i++) {
        struct CNode *x = (struct CNode *)malloc(sizeof(struct CNode));
        x->data = a[i];
        if (!h) h = x; else t->next = x;
        t = x;
    }
    t->next = h;
    return h;
}

struct CNode *removeEvenParityC(struct CNode *head) {
    if (head == NULL) return NULL;
    /* find last node */
    struct CNode *last = head;
    while (last->next != head) last = last->next;

    /* remove even-parity nodes from the front (head changes) */
    while (head != NULL && evenParity(head->data)) {
        if (head->next == head) { free(head); return NULL; }  /* only node left */
        struct CNode *tmp = head;
        head = head->next;
        last->next = head;
        free(tmp);
    }
    /* remove from the rest */
    struct CNode *prev = head, *curr = head->next;
    while (curr != head) {
        if (evenParity(curr->data)) {
            prev->next = curr->next;
            free(curr);
            curr = prev->next;
        } else { prev = curr; curr = curr->next; }
    }
    return head;
}

void printC(struct CNode *h) {
    if (!h) { printf("(empty)\n"); return; }
    struct CNode *t = h;
    do { printf("%d", t->data); t = t->next; if (t != h) printf(" -> "); } while (t != h);
    printf("\n");
}

/* ---------- Doubly linked list ---------- */
struct DNode *buildD(int a[], int n) {
    struct DNode *h = NULL, *t = NULL;
    for (int i = 0; i < n; i++) {
        struct DNode *x = (struct DNode *)malloc(sizeof(struct DNode));
        x->data = a[i]; x->next = NULL; x->prev = t;
        if (t) t->next = x; else h = x;
        t = x;
    }
    return h;
}

struct DNode *removeEvenParityD(struct DNode *head) {
    struct DNode *curr = head;
    while (curr != NULL) {
        struct DNode *next = curr->next;
        if (evenParity(curr->data)) {
            if (curr->prev) curr->prev->next = curr->next; else head = curr->next;
            if (curr->next) curr->next->prev = curr->prev;
            free(curr);
        }
        curr = next;
    }
    return head;
}

void printD(struct DNode *h) {
    if (!h) { printf("(empty)\n"); return; }
    while (h) { printf("%d", h->data); if (h->next) printf(" <=> "); h = h->next; }
    printf("\n");
}

int main() {
    int c[] = {9, 11, 34, 6, 13, 21};
    struct CNode *ch = buildC(c, 6);
    printf("CLL Input : "); printC(ch);
    ch = removeEvenParityC(ch);
    printf("CLL Output: "); printC(ch);

    int d[] = {18, 15, 8, 9, 14};
    struct DNode *dh = buildD(d, 5);
    printf("\nDLL Input : "); printD(dh);
    dh = removeEvenParityD(dh);
    printf("DLL Output: "); printD(dh);
    return 0;
}
