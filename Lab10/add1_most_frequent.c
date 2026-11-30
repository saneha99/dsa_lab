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

int mostFrequent(int arr[], int n) {
    for (int i = 0; i < n; i++) put(arr[i])->val++;
    int best = arr[0], bestFreq = 0;
    for (int i = 0; i < n; i++) {
        int f = find(arr[i])->val;
        if (f > bestFreq || (f == bestFreq && arr[i] > best)) {   /* tie: take the larger value */
            best = arr[i]; bestFreq = f;
        }
    }
    clearTable();
    return best;
}

int main() {
    int a[] = {1, 3, 2, 1, 4, 1};
    int b[] = {10, 20, 10, 20, 30, 20, 20};
    int c[] = {1, 2, 2, 4, 1};
    printf("[1, 3, 2, 1, 4, 1]          -> %d\n", mostFrequent(a, 6));
    printf("[10, 20, 10, 20, 30, 20, 20] -> %d\n", mostFrequent(b, 7));
    printf("[1, 2, 2, 4, 1]             -> %d\n", mostFrequent(c, 5));
    return 0;
}
