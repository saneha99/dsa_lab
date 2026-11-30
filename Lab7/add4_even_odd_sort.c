#include <stdio.h>
#include <stdlib.h>

int inc(const void *x, const void *y) { return *(int *)x - *(int *)y; }
int dec(const void *x, const void *y) { return *(int *)y - *(int *)x; }

void sortEvenOdd(int arr[], int n) {
    int even[n], odd[n], e = 0, o = 0;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) even[e++] = arr[i];     /* index 0 counts as even-placed */
        else            odd[o++]  = arr[i];
    }
    qsort(even, e, sizeof(int), inc);
    qsort(odd, o, sizeof(int), dec);
    int k = 0;
    for (int i = 0; i < e; i++) arr[k++] = even[i];
    for (int i = 0; i < o; i++) arr[k++] = odd[i];
}

void show(int a[], int n) {
    printf("{");
    for (int i = 0; i < n; i++) printf("%d%s", a[i], i < n - 1 ? ", " : "");
    printf("}\n");
}

int main() {
    int a[] = {0, 1, 2, 3, 4, 5, 6, 7};
    printf("Input : "); show(a, 8);
    sortEvenOdd(a, 8);
    printf("Output: "); show(a, 8);

    int b[] = {3, 1, 2, 4, 5, 9, 13, 14, 12};
    printf("Input : "); show(b, 9);
    sortEvenOdd(b, 9);
    printf("Output: "); show(b, 9);
    return 0;
}
