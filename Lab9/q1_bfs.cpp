#include <iostream>
#include <queue>
using namespace std;

const int MAX = 20;

int adj[MAX][MAX], V;

void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }   /* undirected */

void bfs(int start) {
    bool visited[MAX] = {false};
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
    }
    cout << "\n";
}

int main() {
    V = 7;
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
    addEdge(1, 4); addEdge(2, 5); addEdge(2, 6);
    cout << "Graph edges: 0-1 0-2 1-3 1-4 2-5 2-6\n";
    cout << "BFS starting from vertex 0: ";
    bfs(0);
    return 0;
}
