#include <stdio.h>
#include <stdlib.h>

struct Node {
    char data;
    struct Node *prev, *next;
};

struct Node *build(const char *s) {
    struct Node *head = NULL, *tail = NULL;
    for (int i = 0; s[i] != '\0'; i++) {
        struct Node *x = (struct Node *)malloc(sizeof(struct Node));
        x->data = s[i]; x->next = NULL; x->prev = tail;
        if (tail) tail->next = x; else head = x;
        tail = x;
    }
    return head;
}

/* Compare from both ends moving towards the middle */
int isPalindrome(struct Node *head) {
    if (head == NULL) return 1;
    struct Node *left = head, *right = head;
    while (right->next != NULL) right = right->next;   /* go to last node */
    while (left != right && right->next != left) {
        if (left->data != right->data) return 0;
        left = left->next;
        right = right->prev;
    }
    return 1;
}

int main() {
    const char *tests[] = {"madam", "racecar", "abba", "hello"};
    for (int i = 0; i < 4; i++) {
        struct Node *h = build(tests[i]);
        printf("%-8s -> %s\n", tests[i], isPalindrome(h) ? "True" : "False");
    }
    return 0;
}
