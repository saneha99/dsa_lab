#include <iostream>
using namespace std;

const int MAXN = 50;

int grid[MAXN][MAXN], M, N;

void dfs(int r, int c) {
    if (r < 0 || r >= M || c < 0 || c >= N || grid[r][c] != 1) return;
    grid[r][c] = 0;                       /* mark visited by sinking the land */
    dfs(r + 1, c); dfs(r - 1, c);
    dfs(r, c + 1); dfs(r, c - 1);
}

int main() {
    int g[3][3] = {{1, 1, 0}, {0, 1, 0}, {1, 0, 1}};
    M = 3; N = 3;
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) grid[i][j] = g[i][j];

    int islands = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 1) { islands++; dfs(i, j); }
    cout << "Input: grid = [[1,1,0],[0,1,0],[1,0,1]]\n";
    cout << "Output: " << islands << "\n";
    return 0;
}
