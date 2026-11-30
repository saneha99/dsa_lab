#include <iostream>
#include <climits>
using namespace std;

const int V = 6;
const int INF = INT_MAX;

void dijkstra(int g[V][V], int src) {
    int dist[V], par[V];
    bool done[V] = {false};
    for (int i = 0; i < V; i++) { dist[i] = INF; par[i] = -1; }
    dist[src] = 0;
    for (int c = 0; c < V - 1; c++) {
        int u = -1;
        for (int i = 0; i < V; i++)                       /* closest unfinished vertex */
            if (!done[i] && dist[i] != INF && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;
        done[u] = true;
        for (int v = 0; v < V; v++)
            if (g[u][v] && !done[v] && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                par[v] = u;
            }
    }
    cout << "Shortest distances from vertex " << src << ":\n";
    for (int i = 0; i < V; i++) {
        cout << "  to " << i << " : " << dist[i] << "   path: ";
        int path[V], len = 0;
        for (int x = i; x != -1; x = par[x]) path[len++] = x;
        for (int k = len - 1; k >= 0; k--) cout << path[k] << (k ? " -> " : "\n");
    }
}

int main() {
    int g[V][V] = {
        {0, 7, 9, 0, 0, 14},
        {7, 0, 10, 15, 0, 0},
        {9, 10, 0, 11, 0, 2},
        {0, 15, 11, 0, 6, 0},
        {0, 0, 0, 6, 0, 9},
        {14, 0, 2, 0, 9, 0}
    };
    dijkstra(g, 0);
    return 0;
}
