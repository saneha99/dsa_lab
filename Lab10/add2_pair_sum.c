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

int hasPair(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (find(target - arr[i]) != NULL) return 1;     /* complement seen earlier */
        put(arr[i]);
    }
    return 0;
}

int main() {
    int a[] = {0, -1, 2, -3, 1};
    printf("arr = [0, -1, 2, -3, 1], target = -2 -> %s\n", hasPair(a, 5, -2) ? "true" : "false");
    clearTable();
    int b[] = {1, -2, 1, 0, 5};
    printf("arr = [1, -2, 1, 0, 5],  target = 0  -> %s\n", hasPair(b, 5, 0) ? "true" : "false");
    return 0;
}
