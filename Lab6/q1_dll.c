#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev, *next;
};

struct Node *head = NULL;

struct Node *createNode(int val) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = val;
    n->prev = n->next = NULL;
    return n;
}

struct Node *find(int key) {
    struct Node *t = head;
    while (t != NULL && t->data != key) t = t->next;
    return t;
}

void insertBegin(int val) {
    struct Node *n = createNode(val);
    n->next = head;
    if (head != NULL) head->prev = n;
    head = n;
}

void insertEnd(int val) {
    struct Node *n = createNode(val), *t = head;
    if (head == NULL) { head = n; return; }
    while (t->next != NULL) t = t->next;
    t->next = n;
    n->prev = t;
}

void insertAfter(int key, int val) {
    struct Node *t = find(key);
    if (t == NULL) { printf("Node %d not found.\n", key); return; }
    struct Node *n = createNode(val);
    n->next = t->next;
    n->prev = t;
    if (t->next != NULL) t->next->prev = n;
    t->next = n;
}

void insertBefore(int key, int val) {
    struct Node *t = find(key);
    if (t == NULL) { printf("Node %d not found.\n", key); return; }
    if (t == head) { insertBegin(val); return; }
    struct Node *n = createNode(val);
    n->prev = t->prev;
    n->next = t;
    t->prev->next = n;
    t->prev = n;
}

void deleteValue(int key) {
    struct Node *t = find(key);
    if (t == NULL) { printf("Node %d not found.\n", key); return; }
    if (t->prev != NULL) t->prev->next = t->next;   /* not the head */
    else head = t->next;                            /* deleting head */
    if (t->next != NULL) t->next->prev = t->prev;   /* not the last */
    free(t);
    printf("Deleted %d\n", key);
}

void search(int key) {
    struct Node *t = head;
    int pos = 1;
    while (t != NULL) {
        if (t->data == key) { printf("Node %d found at position %d.\n", key, pos); return; }
        t = t->next; pos++;
    }
    printf("Node %d not found.\n", key);
}

void display() {
    struct Node *t = head;
    if (t == NULL) { printf("List is empty.\n"); return; }
    printf("NULL <-> ");
    while (t != NULL) { printf("%d <-> ", t->data); t = t->next; }
    printf("NULL\n");
}

int main() {
    int ch, val, key, opt;
    do {
        printf("\n--- DOUBLY LINKED LIST MENU ---\n");
        printf("1. Insert at beginning\n2. Insert at end\n3. Insert before/after a node\n");
        printf("4. Delete a specific node\n5. Search a node\n6. Display\n0. Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter value: "); scanf("%d", &val); insertBegin(val); break;
        case 2: printf("Enter value: "); scanf("%d", &val); insertEnd(val); break;
        case 3:
            printf("Enter new value: "); scanf("%d", &val);
            printf("Enter existing node value: "); scanf("%d", &key);
            printf("1. Before  2. After: "); scanf("%d", &opt);
            if (opt == 1) insertBefore(key, val); else insertAfter(key, val);
            break;
        case 4: printf("Enter value to delete: "); scanf("%d", &key); deleteValue(key); break;
        case 5: printf("Enter value to search: "); scanf("%d", &key); search(key); break;
        case 6: display(); break;
        case 0: printf("Exiting...\n"); break;
        default: printf("Invalid choice!\n");
        }
    } while (ch != 0);
    return 0;
}
