#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

const int V = 5;

/* ---------------- Kruskal ---------------- */
struct Edge { int u, v, w; };

int parent[V];
int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }

bool cmp(const Edge &a, const Edge &b) { return a.w < b.w; }

void kruskal(vector<Edge> &e) {
    int E = e.size();
    int total = 0;
    for (int i = 0; i < V; i++) parent[i] = i;
    sort(e.begin(), e.end(), cmp);                         /* sort edges by weight */
    cout << "Kruskal MST edges:\n";
    for (int i = 0; i < E; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a != b) {                                      /* adding it makes no cycle */
            parent[a] = b;
            cout << "  " << e[i].u << " - " << e[i].v << "  (weight " << e[i].w << ")\n";
            total += e[i].w;
        }
    }
    cout << "Total weight = " << total << "\n";
}

/* ---------------- Prim ---------------- */
void prim(int g[V][V]) {
    int key[V], par[V], total = 0;
    bool inMST[V] = {false};
    for (int i = 0; i < V; i++) key[i] = INT_MAX;
    key[0] = 0; par[0] = -1;
    for (int c = 0; c < V; c++) {
        int u = -1;
        for (int i = 0; i < V; i++)                        /* pick the cheapest vertex not in MST */
            if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;
        inMST[u] = true;
        for (int v = 0; v < V; v++)
            if (g[u][v] && !inMST[v] && g[u][v] < key[v]) { key[v] = g[u][v]; par[v] = u; }
    }
    cout << "Prim MST edges:\n";
    for (int i = 1; i < V; i++) {
        cout << "  " << par[i] << " - " << i << "  (weight " << g[i][par[i]] << ")\n";
        total += g[i][par[i]];
    }
    cout << "Total weight = " << total << "\n";
}

int main() {
    vector<Edge> edges = {{0,1,2},{0,3,6},{1,2,3},{1,3,8},{1,4,5},{2,4,7},{3,4,9}};
    int E = edges.size();
    int g[V][V] = {{0}};
    for (int i = 0; i < E; i++) g[edges[i].u][edges[i].v] = g[edges[i].v][edges[i].u] = edges[i].w;

    kruskal(edges);
    cout << "\n";
    prim(g);
    return 0;
}
