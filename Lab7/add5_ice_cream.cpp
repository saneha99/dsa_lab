#include <iostream>
#include <vector>
using namespace std;

/* Counting sort on costs, then buy the cheapest bars first */
int maxIceCream(int costs[], int n, int coins) {
    int max = 0;
    for (int i = 0; i < n; i++) if (costs[i] > max) max = costs[i];
    vector<int> count(max + 1, 0);
    for (int i = 0; i < n; i++) count[costs[i]]++;

    int bars = 0;
    for (int c = 1; c <= max && coins >= c; c++) {
        int canBuy = coins / c;                       /* how many bars of cost c we can afford */
        int take = count[c] < canBuy ? count[c] : canBuy;
        bars += take;
        coins -= take * c;
    }
    return bars;
}

int main() {
    int a[] = {1, 3, 2, 4, 1};
    int b[] = {10, 6, 8, 7, 7, 8};
    int c[] = {1, 6, 3, 1, 2, 5};
    cout << "Example 1: " << maxIceCream(a, 5, 7) << "\n";
    cout << "Example 2: " << maxIceCream(b, 6, 5) << "\n";
    cout << "Example 3: " << maxIceCream(c, 6, 20) << "\n";
    return 0;
}
