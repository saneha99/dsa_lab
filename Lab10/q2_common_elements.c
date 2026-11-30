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

int main() {
    int A[] = {1, 2, 3, 4}, B[] = {3, 4, 5, 6};
    for (int i = 0; i < 4; i++) put(A[i]);       /* store all of A in the set */
    printf("Input : A = [1, 2, 3, 4], B = [3, 4, 5, 6]\n");
    printf("Output: ");
    int first = 1;
    for (int i = 0; i < 4; i++) {
        struct Entry *e = find(B[i]);
        if (e != NULL && e->val == 0) {          /* in A, and not printed already */
            printf("%s%d", first ? "" : ", ", B[i]);
            e->val = 1;
            first = 0;
        }
    }
    printf("\n");
    return 0;
}
