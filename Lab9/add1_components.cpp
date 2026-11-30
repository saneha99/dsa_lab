#include <iostream>
using namespace std;

int adj[100][100], V;
bool visited[100];

void dfs(int u) {
    visited[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !visited[v]) dfs(v);
}

int main() {
    int E;
    cin >> V >> E;                          /* V E followed by E lines of (u v) */
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u][v] = adj[v][u] = 1;
    }
    int components = 0;
    for (int i = 0; i < V; i++)
        if (!visited[i]) { dfs(i); components++; }   /* every new DFS start is a new component */
    cout << components << "\n";
    return 0;
}
