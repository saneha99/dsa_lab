#include <iostream>
#include <climits>
using namespace std;

const int MAXN = 20;

int main() {
    int grid[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int m = 3, n = 3;
    int dist[MAXN][MAXN];
    bool done[MAXN][MAXN] = {{false}};
    int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};

    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) dist[i][j] = INT_MAX;
    dist[0][0] = grid[0][0];                         /* cost of the starting cell is included */

    for (int c = 0; c < m * n; c++) {
        int ur = -1, uc = -1;
        for (int i = 0; i < m; i++)                  /* pick the nearest unfinished cell */
            for (int j = 0; j < n; j++)
                if (!done[i][j] && dist[i][j] != INT_MAX &&
                    (ur == -1 || dist[i][j] < dist[ur][uc])) { ur = i; uc = j; }
        if (ur == -1) break;
        done[ur][uc] = true;
        for (int d = 0; d < 4; d++) {
            int r = ur + dr[d], cc = uc + dc[d];
            if (r < 0 || r >= m || cc < 0 || cc >= n) continue;
            if (dist[ur][uc] + grid[r][cc] < dist[r][cc])
                dist[r][cc] = dist[ur][uc] + grid[r][cc];   /* edge weight = destination cell cost */
        }
    }
    cout << "Input: grid = [[1,2,3],[4,5,6],[7,8,9]]\n";
    cout << "Output: " << dist[m - 1][n - 1] << "\n";
    return 0;
}
