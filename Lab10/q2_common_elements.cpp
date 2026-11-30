#include <iostream>
#include <unordered_set>
using namespace std;

int main() {
    int A[] = {1, 2, 3, 4}, B[] = {3, 4, 5, 6};
    unordered_set<int> setA;
    for (int i = 0; i < 4; i++) setA.insert(A[i]);   /* store all of A in the set */
    cout << "Input : A = [1, 2, 3, 4], B = [3, 4, 5, 6]\n";
    cout << "Output: ";
    bool first = true;
    for (int i = 0; i < 4; i++) {
        if (setA.count(B[i])) {                      /* in A */
            cout << (first ? "" : ", ") << B[i];
            setA.erase(B[i]);                        /* remove so it is not printed twice */
            first = false;
        }
    }
    cout << "\n";
    return 0;
}
