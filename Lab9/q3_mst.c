#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 5

/* ---------------- Kruskal ---------------- */
struct Edge { int u, v, w; };

int parent[V];
int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }

int cmp(const void *a, const void *b) { return ((struct Edge *)a)->w - ((struct Edge *)b)->w; }

void kruskal(struct Edge e[], int E) {
    int total = 0;
    for (int i = 0; i < V; i++) parent[i] = i;
    qsort(e, E, sizeof(struct Edge), cmp);                 /* sort edges by weight */
    printf("Kruskal MST edges:\n");
    for (int i = 0; i < E; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a != b) {                                      /* adding it makes no cycle */
            parent[a] = b;
            printf("  %d - %d  (weight %d)\n", e[i].u, e[i].v, e[i].w);
            total += e[i].w;
        }
    }
    printf("Total weight = %d\n", total);
}

/* ---------------- Prim ---------------- */
void prim(int g[V][V]) {
    int key[V], par[V], inMST[V] = {0}, total = 0;
    for (int i = 0; i < V; i++) key[i] = INT_MAX;
    key[0] = 0; par[0] = -1;
    for (int c = 0; c < V; c++) {
        int u = -1;
        for (int i = 0; i < V; i++)                        /* pick the cheapest vertex not in MST */
            if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;
        inMST[u] = 1;
        for (int v = 0; v < V; v++)
            if (g[u][v] && !inMST[v] && g[u][v] < key[v]) { key[v] = g[u][v]; par[v] = u; }
    }
    printf("Prim MST edges:\n");
    for (int i = 1; i < V; i++) {
        printf("  %d - %d  (weight %d)\n", par[i], i, g[i][par[i]]);
        total += g[i][par[i]];
    }
    printf("Total weight = %d\n", total);
}

int main() {
    struct Edge edges[] = {{0,1,2},{0,3,6},{1,2,3},{1,3,8},{1,4,5},{2,4,7},{3,4,9}};
    int E = 7;
    int g[V][V] = {0};
    for (int i = 0; i < E; i++) g[edges[i].u][edges[i].v] = g[edges[i].v][edges[i].u] = edges[i].w;

    kruskal(edges, E);
    printf("\n");
    prim(g);
    return 0;
}
