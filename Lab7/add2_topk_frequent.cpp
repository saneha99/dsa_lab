#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Pair { int val, freq; };

/* higher frequency first; on a tie the larger value first */
bool cmp(const Pair &a, const Pair &b) {
    if (a.freq != b.freq) return a.freq > b.freq;
    return a.val > b.val;
}

void topK(int arr[], int n, int k) {
    sort(arr, arr + n);                           /* equal values become adjacent */
    vector<Pair> p;
    for (int i = 0; i < n; i++) {
        if (!p.empty() && p.back().val == arr[i]) p.back().freq++;
        else p.push_back({arr[i], 1});
    }
    int m = p.size();
    sort(p.begin(), p.end(), cmp);
    cout << "[";
    for (int i = 0; i < k && i < m; i++) {
        cout << p[i].val;
        if (i < k - 1 && i < m - 1) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    int a[] = {3, 1, 4, 4, 5, 2, 6, 1};
    cout << "Example 1 (k=2): "; topK(a, 8, 2);
    int b[] = {7, 10, 11, 5, 2, 5, 5, 7, 11, 8, 9};
    cout << "Example 2 (k=4): "; topK(b, 11, 4);
    return 0;
}
