#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

void sortEvenOdd(int arr[], int n) {
    vector<int> even, odd;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) even.push_back(arr[i]);     /* index 0 counts as even-placed */
        else            odd.push_back(arr[i]);
    }
    sort(even.begin(), even.end());
    sort(odd.begin(), odd.end(), greater<int>());
    int k = 0;
    for (size_t i = 0; i < even.size(); i++) arr[k++] = even[i];
    for (size_t i = 0; i < odd.size(); i++) arr[k++] = odd[i];
}

void show(int a[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        cout << a[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}\n";
}

int main() {
    int a[] = {0, 1, 2, 3, 4, 5, 6, 7};
    cout << "Input : "; show(a, 8);
    sortEvenOdd(a, 8);
    cout << "Output: "; show(a, 8);

    int b[] = {3, 1, 2, 4, 5, 9, 13, 14, 12};
    cout << "Input : "; show(b, 9);
    sortEvenOdd(b, 9);
    cout << "Output: "; show(b, 9);
    return 0;
}
