#include <iostream>
using namespace std;

// (a) Linear-time solution using the expected sum.
int missingLinear(int arr[], int n) {
    long long expected = 1LL * n * (n + 1) / 2;
    long long actual = 0;

    for (int i = 0; i < n - 1; i++)
        actual += arr[i];

    return static_cast<int>(expected - actual);
}

// (b) Binary-search solution.
// Array must be sorted and contain distinct values from 1 to n.
int missingBinary(int arr[], int n) {
    int low = 0, high = n - 2;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        // If no number is missing before/equal mid, arr[mid] == mid + 1.
        if (arr[mid] == mid + 1)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return low + 1;
}

int main() {
    int arr[] = {1, 2, 3, 4, 6, 7, 8};
    int n = 8;

    cout << "Missing number (Linear): " << missingLinear(arr, n) << endl;
    cout << "Missing number (Binary Search): " << missingBinary(arr, n) << endl;

    return 0;
}
// Linear: O(n), Binary Search: O(log n)
