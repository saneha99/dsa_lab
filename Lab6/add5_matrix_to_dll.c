#include <stdio.h>
#include <stdlib.h>

#define R 3
#define C 3

struct Node {
    int data;
    struct Node *next, *prev, *up, *down;
};

struct Node *newNode(int v) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = v;
    n->next = n->prev = n->up = n->down = NULL;
    return n;
}

/* Create all nodes, then link each one to its four neighbours */
struct Node *construct(int m[R][C]) {
    struct Node *node[R][C];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            node[i][j] = newNode(m[i][j]);

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (j + 1 < C) node[i][j]->next = node[i][j + 1];
            if (j - 1 >= 0) node[i][j]->prev = node[i][j - 1];
            if (i - 1 >= 0) node[i][j]->up = node[i - 1][j];
            if (i + 1 < R) node[i][j]->down = node[i + 1][j];
        }
    return node[0][0];
}

void printVal(struct Node *n) {
    if (n) printf("%4d", n->data); else printf("NULL");
}

int main() {
    int m[R][C] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    struct Node *head = construct(m);

    printf("Matrix printed using next / down pointers:\n");
    for (struct Node *row = head; row != NULL; row = row->down) {
        for (struct Node *col = row; col != NULL; col = col->next)
            printf("%d ", col->data);
        printf("\n");
    }

    printf("\nPointers of every node (prev, next, up, down):\n");
    for (struct Node *row = head; row != NULL; row = row->down)
        for (struct Node *col = row; col != NULL; col = col->next) {
            printf("Node %d : prev=", col->data); printVal(col->prev);
            printf(" next="); printVal(col->next);
            printf(" up="); printVal(col->up);
            printf(" down="); printVal(col->down);
            printf("\n");
        }
    return 0;
}
