#include <stdio.h>
#include <string.h>

/* Counting sort on costs, then buy the cheapest bars first */
int maxIceCream(int costs[], int n, int coins) {
    int max = 0;
    for (int i = 0; i < n; i++) if (costs[i] > max) max = costs[i];
    int count[max + 1];
    memset(count, 0, sizeof(count));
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
    printf("Example 1: %d\n", maxIceCream(a, 5, 7));
    printf("Example 2: %d\n", maxIceCream(b, 6, 5));
    printf("Example 3: %d\n", maxIceCream(c, 6, 20));
    return 0;
}
