#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int nums[] = {2, 3, 2, 4, 3, 2}, n = 6;
    unordered_map<int, int> freq;                       /* number -> count */
    for (int i = 0; i < n; i++) freq[nums[i]]++;        /* count each number */
    cout << "Input: nums = [2, 3, 2, 4, 3, 2]\nOutput:\n";
    for (int i = 0; i < n; i++) {                       /* print in order of first appearance */
        int f = freq[nums[i]];
        if (f > 0) {
            cout << "  " << nums[i] << " -> " << f << " time" << (f > 1 ? "s" : "") << "\n";
            freq[nums[i]] = -f;                         /* mark as printed */
        }
    }
    return 0;
}
