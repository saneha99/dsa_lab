#include <stdio.h>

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
    printf("Input: [3,2,3]          Output: %d\n", majorityElement(a, 3));
    printf("Input: [2,2,1,1,1,2,2]  Output: %d\n", majorityElement(b, 7));
    return 0;
}
