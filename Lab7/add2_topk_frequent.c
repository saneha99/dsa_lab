#include <stdio.h>
#include <stdlib.h>

struct Pair { int val, freq; };

/* higher frequency first; on a tie the larger value first */
int cmp(const void *x, const void *y) {
    const struct Pair *a = x, *b = y;
    if (a->freq != b->freq) return b->freq - a->freq;
    return b->val - a->val;
}

int cmpInt(const void *x, const void *y) { return *(int *)x - *(int *)y; }

void topK(int arr[], int n, int k) {
    qsort(arr, n, sizeof(int), cmpInt);           /* equal values become adjacent */
    struct Pair p[n];
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (m > 0 && p[m - 1].val == arr[i]) p[m - 1].freq++;
        else { p[m].val = arr[i]; p[m].freq = 1; m++; }
    }
    qsort(p, m, sizeof(struct Pair), cmp);
    printf("[");
    for (int i = 0; i < k && i < m; i++) printf("%d%s", p[i].val, (i < k - 1 && i < m - 1) ? ", " : "");
    printf("]\n");
}

int main() {
    int a[] = {3, 1, 4, 4, 5, 2, 6, 1};
    printf("Example 1 (k=2): "); topK(a, 8, 2);
    int b[] = {7, 10, 11, 5, 2, 5, 5, 7, 11, 8, 9};
    printf("Example 2 (k=4): "); topK(b, 11, 4);
    return 0;
}
