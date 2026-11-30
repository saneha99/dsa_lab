#include <stdio.h>
#include <stdlib.h>

#define SIZE 101

/* Simple hash table with chaining: key -> value (count) */
struct Entry {
    long long key;
    int val;
    struct Entry *next;
};
struct Entry *table[SIZE];

int hash(long long key) {
    if (key < 0) key = -key;
    return (int)(key % SIZE);
}

struct Entry *find(long long key) {
    struct Entry *e = table[hash(key)];
    while (e != NULL && e->key != key) e = e->next;
    return e;
}

/* Insert key if absent (value = 0) and return its entry */
struct Entry *put(long long key) {
    struct Entry *e = find(key);
    if (e != NULL) return e;
    e = (struct Entry *)malloc(sizeof(struct Entry));
    e->key = key; e->val = 0;
    e->next = table[hash(key)];
    table[hash(key)] = e;
    return e;
}

void clearTable() {
    for (int i = 0; i < SIZE; i++) {
        struct Entry *e = table[i];
        while (e) { struct Entry *t = e; e = e->next; free(t); }
        table[i] = NULL;
    }
}

struct Node {
    int data;
    struct Node *next;
};

struct Node *push(struct Node *head, int v) {           /* insert at front */
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->next = head;
    return n;
}

struct Node *build(int a[], int n) {
    struct Node *head = NULL;
    for (int i = n - 1; i >= 0; i--) head = push(head, a[i]);
    return head;
}

void printList(struct Node *h) {
    while (h) { printf("%d%s", h->data, h->next ? " -> " : ""); h = h->next; }
    printf("\n");
}

void solve(struct Node *h1, struct Node *h2) {
    struct Node *uni = NULL, *inter = NULL;
    for (struct Node *t = h1; t; t = t->next) put(t->data);        /* hash all of list 1 */
    for (struct Node *t = h2; t; t = t->next) {
        struct Entry *e = find(t->data);
        if (e != NULL) inter = push(inter, t->data);               /* present in both */
        else uni = push(uni, t->data);                             /* only in list 2 */
    }
    for (struct Node *t = h1; t; t = t->next) uni = push(uni, t->data);   /* everything from list 1 */
    printf("Intersection List: "); printList(inter);
    printf("Union List       : "); printList(uni);
    clearTable();
}

int main() {
    int a1[] = {10, 15, 4, 20}, b1[] = {8, 4, 2, 10};
    printf("head1: 10 -> 15 -> 4 -> 20\nhead2: 8 -> 4 -> 2 -> 10\n");
    solve(build(a1, 4), build(b1, 4));

    int a2[] = {1, 2, 3, 4}, b2[] = {3, 4, 8, 10};
    printf("\nhead1: 1 -> 2 -> 3 -> 4\nhead2: 3 -> 4 -> 8 -> 10\n");
    solve(build(a2, 4), build(b2, 4));
    return 0;
}
