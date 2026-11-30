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

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v; n->next = NULL;
    return n;
}

/* Store the address of every visited node; seeing an address twice means a loop */
int hasLoop(struct Node *head) {
    while (head != NULL) {
        if (find((long long)(size_t)head) != NULL) return 1;
        put((long long)(size_t)head);
        head = head->next;
    }
    return 0;
}

int main() {
    struct Node *n1 = newNode(1), *n2 = newNode(2), *n3 = newNode(3), *n4 = newNode(4);
    n1->next = n2; n2->next = n3; n3->next = n4;
    n4->next = n2;                                       /* 4 -> 2 creates a loop */
    printf("1 -> 2 -> 3 -> 4 -> 2 (back to node 2)\n");
    printf("Output: %s\n", hasLoop(n1) ? "true" : "false");

    clearTable();
    n4->next = NULL;
    printf("1 -> 2 -> 3 -> 4 -> NULL\n");
    printf("Output: %s\n", hasLoop(n1) ? "true" : "false");
    return 0;
}
