#include <iostream>
using namespace std;

const int MAX = 20;

int adj[MAX][MAX], V;
bool visited[MAX];

void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }

void dfs(int u) {
    visited[u] = true;
    cout << u << " ";
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !visited[v])
            dfs(v);
}

int main() {
    V = 7;
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
    addEdge(1, 4); addEdge(2, 5); addEdge(2, 6);
    cout << "Graph edges: 0-1 0-2 1-3 1-4 2-5 2-6\n";
    cout << "DFS starting from vertex 0: ";
    dfs(0);
    cout << "\n";
    return 0;
}
