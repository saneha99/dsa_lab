#include <stdio.h>
#include <string.h>

#define MAX 20

int adj[MAX][MAX], V;

void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }   /* undirected */

void bfs(int start) {
    int visited[MAX] = {0}, queue[MAX], front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
    }
    printf("\n");
}

int main() {
    V = 7;
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
    addEdge(1, 4); addEdge(2, 5); addEdge(2, 6);
    printf("Graph edges: 0-1 0-2 1-3 1-4 2-5 2-6\n");
    printf("BFS starting from vertex 0: ");
    bfs(0);
    return 0;
}
