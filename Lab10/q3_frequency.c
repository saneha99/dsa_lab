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
    int nums[] = {2, 3, 2, 4, 3, 2}, n = 6;
    for (int i = 0; i < n; i++) put(nums[i])->val++;    /* count each number */
    printf("Input: nums = [2, 3, 2, 4, 3, 2]\nOutput:\n");
    for (int i = 0; i < n; i++) {                       /* print in order of first appearance */
        struct Entry *e = find(nums[i]);
        if (e->val > 0) {
            printf("  %d -> %d time%s\n", nums[i], e->val, e->val > 1 ? "s" : "");
            e->val = -e->val;                           /* mark as printed */
        }
    }
    return 0;
}
