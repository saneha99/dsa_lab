#include <iostream>
using namespace std;

void swap(int& a, int& b) { int t = a; a = b; b = t; }

/* max-heap heapify -> increasing order */
void heapifyMax(int a[], int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) { swap(a[i], a[largest]); heapifyMax(a, n, largest); }
}

/* min-heap heapify -> decreasing order */
void heapifyMin(int a[], int n, int i) {
    int smallest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] < a[smallest]) smallest = l;
    if (r < n && a[r] < a[smallest]) smallest = r;
    if (smallest != i) { swap(a[i], a[smallest]); heapifyMin(a, n, smallest); }
}

void heapSortInc(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapifyMax(a, n, i);   /* build max heap */
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);                                       /* move max to the end */
        heapifyMax(a, i, 0);
    }
}

void heapSortDec(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapifyMin(a, n, i);   /* build min heap */
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapifyMin(a, i, 0);
    }
}

void show(int a[], int n) { for (int i = 0; i < n; i++) cout << a[i] << " "; cout << "\n"; }

int main() {
    int a[] = {12, 11, 13, 5, 6, 7, 20, 1};
    int b[] = {12, 11, 13, 5, 6, 7, 20, 1};
    cout << "Original            : "; show(a, 8);
    heapSortInc(a, 8);
    cout << "Heapsort (Increasing): "; show(a, 8);
    heapSortDec(b, 8);
    cout << "Heapsort (Decreasing): "; show(b, 8);
    return 0;
}
