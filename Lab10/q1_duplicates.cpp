#include <iostream>
#include <unordered_set>
using namespace std;

/* Hash set (STL unordered_set, chaining inside) */
bool containsDuplicate(int nums[], int n) {
    unordered_set<int> seen;
    for (int i = 0; i < n; i++) {
        if (seen.count(nums[i])) return true;   /* already in the set */
        seen.insert(nums[i]);                   /* add to the set */
    }
    return false;
}

int main() {
    int a[] = {1, 2, 3, 1};
    cout << "Input : nums = [1, 2, 3, 1]\n";
    cout << "Output: " << (containsDuplicate(a, 4) ? "true" : "false") << "\n";
    int b[] = {1, 2, 3, 4};
    cout << "Input : nums = [1, 2, 3, 4]\n";
    cout << "Output: " << (containsDuplicate(b, 4) ? "true" : "false") << "\n";
    return 0;
}
