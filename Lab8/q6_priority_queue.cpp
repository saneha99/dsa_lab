#include <iostream>
using namespace std;

const int MAX = 100;

/* Max priority queue: the element with the highest priority value is served first */
int heap[MAX], size = 0;

void swap(int& a, int& b) { int t = a; a = b; b = t; }

void insert(int val) {
    if (size == MAX) { cout << "Queue full\n"; return; }
    int i = size++;
    heap[i] = val;
    while (i > 0 && heap[(i - 1) / 2] < heap[i]) {      /* bubble up */
        swap(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

int peek() { return size ? heap[0] : -1; }

int extractMax() {
    if (size == 0) { cout << "Queue empty\n"; return -1; }
    int top = heap[0];
    heap[0] = heap[--size];
    int i = 0;
    while (true) {                                      /* bubble down */
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < size && heap[l] > heap[m]) m = l;
        if (r < size && heap[r] > heap[m]) m = r;
        if (m == i) break;
        swap(heap[i], heap[m]);
        i = m;
    }
    return top;
}

void display() {
    cout << "Heap array: ";
    for (int i = 0; i < size; i++) cout << heap[i] << " ";
    cout << "\n";
}

int main() {
    int vals[] = {30, 10, 50, 20, 60, 40};
    for (int i = 0; i < 6; i++) { insert(vals[i]); cout << "Inserted " << vals[i] << "\n"; }
    display();
    cout << "Highest priority (peek): " << peek() << "\n";
    cout << "Serving in priority order: ";
    while (size > 0) cout << extractMax() << " ";
    cout << "\n";
    return 0;
}
