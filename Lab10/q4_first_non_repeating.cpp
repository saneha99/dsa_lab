#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int a[] = {4, 5, 1, 2, 0, 4}, n = 6;
    unordered_map<int, int> freq;
    for (int i = 0; i < n; i++) freq[a[i]]++;           /* pass 1: count frequencies */
    cout << "Input : [4, 5, 1, 2, 0, 4]\n";
    for (int i = 0; i < n; i++)                         /* pass 2: first element with count 1 */
        if (freq[a[i]] == 1) {
            cout << "Output: " << a[i] << "\n";
            return 0;
        }
    cout << "Output: no non-repeating element\n";
    return 0;
}
