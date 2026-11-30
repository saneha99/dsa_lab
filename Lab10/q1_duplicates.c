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

int containsDuplicate(int nums[], int n) {
    for (int i = 0; i < n; i++) {
        if (find(nums[i]) != NULL) return 1;    /* already in the set */
        put(nums[i]);                           /* add to the set */
    }
    return 0;
}

int main() {
    int a[] = {1, 2, 3, 1};
    printf("Input : nums = [1, 2, 3, 1]\n");
    printf("Output: %s\n", containsDuplicate(a, 4) ? "true" : "false");
    clearTable();
    int b[] = {1, 2, 3, 4};
    printf("Input : nums = [1, 2, 3, 4]\n");
    printf("Output: %s\n", containsDuplicate(b, 4) ? "true" : "false");
    return 0;
}
