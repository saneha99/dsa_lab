#include <iostream>
#include <unordered_set>
using namespace std;

bool hasPair(int arr[], int n, int target) {
    unordered_set<int> seen;
    for (int i = 0; i < n; i++) {
        if (seen.count(target - arr[i])) return true;    /* complement seen earlier */
        seen.insert(arr[i]);
    }
    return false;
}

int main() {
    int a[] = {0, -1, 2, -3, 1};
    cout << "arr = [0, -1, 2, -3, 1], target = -2 -> " << (hasPair(a, 5, -2) ? "true" : "false") << "\n";
    int b[] = {1, -2, 1, 0, 5};
    cout << "arr = [1, -2, 1, 0, 5],  target = 0  -> " << (hasPair(b, 5, 0) ? "true" : "false") << "\n";
    return 0;
}
