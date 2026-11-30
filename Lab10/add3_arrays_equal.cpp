#include <iostream>
#include <unordered_map>
using namespace std;

bool areEqual(int a[], int b[], int n) {
    unordered_map<int, int> freq;
    for (int i = 0; i < n; i++) freq[a[i]]++;            /* count elements of a */
    for (int i = 0; i < n; i++) {
        auto it = freq.find(b[i]);
        if (it == freq.end() || it->second == 0) return false;
        it->second--;                                    /* cancel with elements of b */
    }
    return true;
}

int main() {
    int a1[] = {1, 2, 5, 4, 0}, b1[] = {2, 4, 5, 0, 1};
    int a2[] = {1, 2, 5, 4, 0, 2, 1}, b2[] = {2, 4, 5, 0, 1, 1, 2};
    int a3[] = {1, 7, 1}, b3[] = {7, 7, 1};
    cout << "Example 1: " << (areEqual(a1, b1, 5) ? "true" : "false") << "\n";
    cout << "Example 2: " << (areEqual(a2, b2, 7) ? "true" : "false") << "\n";
    cout << "Example 3: " << (areEqual(a3, b3, 3) ? "true" : "false") << "\n";
    return 0;
}
