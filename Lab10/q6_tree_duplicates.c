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

struct TNode {
    int data;
    struct TNode *left, *right;
};

struct TNode *newNode(int v) {
    struct TNode *n = (struct TNode *)malloc(sizeof(struct TNode));
    n->data = v; n->left = n->right = NULL;
    return n;
}

int hasDuplicate(struct TNode *root) {
    if (root == NULL) return 0;
    if (find(root->data) != NULL) return 1;              /* value already seen */
    put(root->data);
    return hasDuplicate(root->left) || hasDuplicate(root->right);
}

int main() {
    /*      1
           / \
          2   3
         / \
        4   2     <- 2 repeats   */
    struct TNode *r = newNode(1);
    r->left = newNode(2); r->right = newNode(3);
    r->left->left = newNode(4); r->left->right = newNode(2);
    printf("Tree 1: %s\n", hasDuplicate(r) ? "Duplicates Found" : "No Duplicates");

    clearTable();
    r->left->right->data = 5;
    printf("Tree 2 (the repeated 2 changed to 5): %s\n", hasDuplicate(r) ? "Duplicates Found" : "No Duplicates");
    return 0;
}
