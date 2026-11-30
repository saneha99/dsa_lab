#include <stdio.h>

void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* Each pass places the minimum at the left end and the maximum at the right end */
void doubleSelectionSort(int a[], int n) {
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        int min = i, max = i;
        for (int k = i; k <= j; k++) {
            if (a[k] < a[min]) min = k;
            if (a[k] > a[max]) max = k;
        }
        swap(&a[i], &a[min]);
        if (max == i) max = min;     /* the max was at i and has just been moved to min's position */
        swap(&a[j], &a[max]);
    }
}

int main() {
    int a[] = {64, 25, 12, 22, 11, 90, 3, 45, 7}, n = 9;
    printf("Before: ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    doubleSelectionSort(a, n);
    printf("\nAfter : ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
