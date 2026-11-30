#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item { int sum, i, j; };

struct Item heap[1000];
int hsize = 0;

void push(struct Item x) {
    int c = hsize++;
    heap[c] = x;
    while (c > 0 && heap[(c - 1) / 2].sum < heap[c].sum) {
        struct Item t = heap[c]; heap[c] = heap[(c - 1) / 2]; heap[(c - 1) / 2] = t;
        c = (c - 1) / 2;
    }
}

struct Item pop() {
    struct Item top = heap[0];
    heap[0] = heap[--hsize];
    int p = 0;
    while (1) {
        int l = 2 * p + 1, r = 2 * p + 2, m = p;
        if (l < hsize && heap[l].sum > heap[m].sum) m = l;
        if (r < hsize && heap[r].sum > heap[m].sum) m = r;
        if (m == p) break;
        struct Item t = heap[p]; heap[p] = heap[m]; heap[m] = t;
        p = m;
    }
    return top;
}

int desc(const void *x, const void *y) { return *(int *)y - *(int *)x; }

void maxSumCombination(int a[], int b[], int n, int k) {
    qsort(a, n, sizeof(int), desc);
    qsort(b, n, sizeof(int), desc);
    static int visited[50][50];
    memset(visited, 0, sizeof(visited));
    hsize = 0;
    struct Item s = {a[0] + b[0], 0, 0};
    push(s);
    visited[0][0] = 1;
    printf("[");
    for (int c = 0; c < k; c++) {
        struct Item t = pop();
        printf("%d%s", t.sum, c < k - 1 ? ", " : "");
        if (t.i + 1 < n && !visited[t.i + 1][t.j]) {
            visited[t.i + 1][t.j] = 1;
            struct Item x = {a[t.i + 1] + b[t.j], t.i + 1, t.j}; push(x);
        }
        if (t.j + 1 < n && !visited[t.i][t.j + 1]) {
            visited[t.i][t.j + 1] = 1;
            struct Item x = {a[t.i] + b[t.j + 1], t.i, t.j + 1}; push(x);
        }
    }
    printf("]\n");
}

int main() {
    int a1[] = {3, 2}, b1[] = {1, 4};
    printf("Example 1 (k=2): "); maxSumCombination(a1, b1, 2, 2);
    int a2[] = {1, 4, 2, 3}, b2[] = {2, 5, 1, 6};
    printf("Example 2 (k=3): "); maxSumCombination(a2, b2, 4, 3);
    return 0;
}
