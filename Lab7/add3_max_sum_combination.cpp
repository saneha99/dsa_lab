#include <iostream>
#include <algorithm>
#include <functional>
#include <cstring>
using namespace std;

struct Item { int sum, i, j; };

Item heap[1000];
int hsize = 0;

void push(Item x) {
    int c = hsize++;
    heap[c] = x;
    while (c > 0 && heap[(c - 1) / 2].sum < heap[c].sum) {
        Item t = heap[c]; heap[c] = heap[(c - 1) / 2]; heap[(c - 1) / 2] = t;
        c = (c - 1) / 2;
    }
}

Item pop() {
    Item top = heap[0];
    heap[0] = heap[--hsize];
    int p = 0;
    while (true) {
        int l = 2 * p + 1, r = 2 * p + 2, m = p;
        if (l < hsize && heap[l].sum > heap[m].sum) m = l;
        if (r < hsize && heap[r].sum > heap[m].sum) m = r;
        if (m == p) break;
        Item t = heap[p]; heap[p] = heap[m]; heap[m] = t;
        p = m;
    }
    return top;
}

void maxSumCombination(int a[], int b[], int n, int k) {
    sort(a, a + n, greater<int>());
    sort(b, b + n, greater<int>());
    static bool visited[50][50];
    memset(visited, 0, sizeof(visited));
    hsize = 0;
    Item s = {a[0] + b[0], 0, 0};
    push(s);
    visited[0][0] = true;
    cout << "[";
    for (int c = 0; c < k; c++) {
        Item t = pop();
        cout << t.sum;
        if (c < k - 1) cout << ", ";
        if (t.i + 1 < n && !visited[t.i + 1][t.j]) {
            visited[t.i + 1][t.j] = true;
            Item x = {a[t.i + 1] + b[t.j], t.i + 1, t.j}; push(x);
        }
        if (t.j + 1 < n && !visited[t.i][t.j + 1]) {
            visited[t.i][t.j + 1] = true;
            Item x = {a[t.i] + b[t.j + 1], t.i, t.j + 1}; push(x);
        }
    }
    cout << "]\n";
}

int main() {
    int a1[] = {3, 2}, b1[] = {1, 4};
    cout << "Example 1 (k=2): "; maxSumCombination(a1, b1, 2, 2);
    int a2[] = {1, 4, 2, 3}, b2[] = {2, 5, 1, 6};
    cout << "Example 2 (k=3): "; maxSumCombination(a2, b2, 4, 3);
    return 0;
}
