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

int areEqual(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) put(a[i])->val++;        /* count elements of a */
    for (int i = 0; i < n; i++) {
        struct Entry *e = find(b[i]);
        if (e == NULL || e->val == 0) { clearTable(); return 0; }
        e->val--;                                        /* cancel with elements of b */
    }
    clearTable();
    return 1;
}

int main() {
    int a1[] = {1, 2, 5, 4, 0}, b1[] = {2, 4, 5, 0, 1};
    int a2[] = {1, 2, 5, 4, 0, 2, 1}, b2[] = {2, 4, 5, 0, 1, 1, 2};
    int a3[] = {1, 7, 1}, b3[] = {7, 7, 1};
    printf("Example 1: %s\n", areEqual(a1, b1, 5) ? "true" : "false");
    printf("Example 2: %s\n", areEqual(a2, b2, 7) ? "true" : "false");
    printf("Example 3: %s\n", areEqual(a3, b3, 3) ? "true" : "false");
    return 0;
}
