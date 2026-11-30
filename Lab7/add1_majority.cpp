#include <iostream>
using namespace std;

/* Boyer-Moore Voting Algorithm: O(n) time, O(1) space */
int majorityElement(int nums[], int n) {
    int candidate = 0, count = 0;
    for (int i = 0; i < n; i++) {
        if (count == 0) candidate = nums[i];
        count += (nums[i] == candidate) ? 1 : -1;
    }
    return candidate;
}

int main() {
    int a[] = {3, 2, 3};
    int b[] = {2, 2, 1, 1, 1, 2, 2};
    cout << "Input: [3,2,3]          Output: " << majorityElement(a, 3) << "\n";
    cout << "Input: [2,2,1,1,1,2,2]  Output: " << majorityElement(b, 7) << "\n";
    return 0;
}
