#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *createCircular(int a[], int n) {
    struct Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        struct Node *x = (struct Node *)malloc(sizeof(struct Node));
        x->data = a[i];
        if (head == NULL) head = x; else tail->next = x;
        tail = x;
    }
    tail->next = head;      /* close the circle */
    return head;
}

/* Prints every value once and then the head value again */
void displayCircular(struct Node *head) {
    if (head == NULL) return;
    struct Node *t = head;
    do {
        printf("%d ", t->data);
        t = t->next;
    } while (t != head);
    printf("%d\n", head->data);
}

int main() {
    int a[] = {20, 100, 40, 80, 60};
    struct Node *head = createCircular(a, 5);
    printf("Input : 20 -> 100 -> 40 -> 80 -> 60\n");
    printf("Output: ");
    displayCircular(head);
    return 0;
}
