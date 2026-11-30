#include <stdio.h>

#define MAX 20

int adj[MAX][MAX], visited[MAX], V;

void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }

void dfs(int u) {
    visited[u] = 1;
    printf("%d ", u);
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !visited[v])
            dfs(v);
}

int main() {
    V = 7;
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
    addEdge(1, 4); addEdge(2, 5); addEdge(2, 6);
    printf("Graph edges: 0-1 0-2 1-3 1-4 2-5 2-6\n");
    printf("DFS starting from vertex 0: ");
    dfs(0);
    printf("\n");
    return 0;
}
