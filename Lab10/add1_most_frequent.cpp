#include <iostream>
#include <unordered_map>
using namespace std;

int mostFrequent(int arr[], int n) {
    unordered_map<int, int> freq;                       /* number -> count */
    for (int i = 0; i < n; i++) freq[arr[i]]++;
    int best = arr[0], bestFreq = 0;
    for (int i = 0; i < n; i++) {
        int f = freq[arr[i]];
        if (f > bestFreq || (f == bestFreq && arr[i] > best)) {   /* tie: take the larger value */
            best = arr[i]; bestFreq = f;
        }
    }
    return best;
}

int main() {
    int a[] = {1, 3, 2, 1, 4, 1};
    int b[] = {10, 20, 10, 20, 30, 20, 20};
    int c[] = {1, 2, 2, 4, 1};
    cout << "[1, 3, 2, 1, 4, 1]          -> " << mostFrequent(a, 6) << "\n";
    cout << "[10, 20, 10, 20, 30, 20, 20] -> " << mostFrequent(b, 7) << "\n";
    cout << "[1, 2, 2, 4, 1]             -> " << mostFrequent(c, 5) << "\n";
    return 0;
}
