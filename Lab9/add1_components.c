#include <stdio.h>

int adj[100][100], visited[100], V;

void dfs(int u) {
    visited[u] = 1;
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !visited[v]) dfs(v);
}

int main() {
    int E;
    scanf("%d %d", &V, &E);                 /* V E followed by E lines of (u v) */
    for (int i = 0; i < E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u][v] = adj[v][u] = 1;
    }
    int components = 0;
    for (int i = 0; i < V; i++)
        if (!visited[i]) { dfs(i); components++; }   /* every new DFS start is a new component */
    printf("%d\n", components);
    return 0;
}
