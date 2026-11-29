#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

struct Node *createNode(int val) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = val;
    n->next = n;
    return n;
}

struct Node *lastNode() {
    struct Node *t = head;
    while (t->next != head) t = t->next;
    return t;
}

void insertBegin(int val) {
    struct Node *n = createNode(val);
    if (head == NULL) { head = n; return; }
    n->next = head;
    lastNode()->next = n;
    head = n;
}

void insertEnd(int val) {
    struct Node *n = createNode(val);
    if (head == NULL) { head = n; return; }
    struct Node *last = lastNode();
    last->next = n;
    n->next = head;
}

void insertAfter(int key, int val) {
    if (head == NULL) { printf("List is empty.\n"); return; }
    struct Node *t = head;
    do {
        if (t->data == key) {
            struct Node *n = createNode(val);
            n->next = t->next;
            t->next = n;
            return;
        }
        t = t->next;
    } while (t != head);
    printf("Node %d not found.\n", key);
}

void insertBefore(int key, int val) {
    if (head == NULL) { printf("List is empty.\n"); return; }
    if (head->data == key) { insertBegin(val); return; }
    struct Node *t = head;
    do {
        if (t->next->data == key) {
            struct Node *n = createNode(val);
            n->next = t->next;
            t->next = n;
            return;
        }
        t = t->next;
    } while (t != head);
    printf("Node %d not found.\n", key);
}

void deleteValue(int key) {
    if (head == NULL) { printf("List is empty.\n"); return; }
    struct Node *curr = head, *prev = lastNode();
    do {
        if (curr->data == key) {
            if (curr == head && curr->next == head) head = NULL;   /* only node */
            else {
                prev->next = curr->next;
                if (curr == head) head = curr->next;               /* deleting head */
            }
            free(curr);
            printf("Deleted %d\n", key);
            return;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != head);
    printf("Node %d not found.\n", key);
}

void search(int key) {
    if (head == NULL) { printf("List is empty.\n"); return; }
    struct Node *t = head;
    int pos = 1;
    do {
        if (t->data == key) { printf("Node %d found at position %d.\n", key, pos); return; }
        t = t->next; pos++;
    } while (t != head);
    printf("Node %d not found.\n", key);
}

void display() {
    if (head == NULL) { printf("List is empty.\n"); return; }
    struct Node *t = head;
    do { printf("%d -> ", t->data); t = t->next; } while (t != head);
    printf("(back to head %d)\n", head->data);
}

int main() {
    int ch, val, key, opt;
    do {
        printf("\n--- CIRCULAR LINKED LIST MENU ---\n");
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
