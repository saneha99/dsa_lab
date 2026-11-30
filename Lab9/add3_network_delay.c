#include <stdio.h>
#include <limits.h>

#define INF INT_MAX

int networkDelay(int times[][3], int E, int N, int K) {
    int dist[N + 1];
    for (int i = 1; i <= N; i++) dist[i] = INF;
    dist[K] = 0;
    for (int i = 1; i < N; i++)                      /* Bellman-Ford: relax all edges N-1 times */
        for (int e = 0; e < E; e++) {
            int u = times[e][0], v = times[e][1], w = times[e][2];
            if (dist[u] != INF && dist[u] + w < dist[v]) dist[v] = dist[u] + w;
        }
    int ans = 0;
    for (int i = 1; i <= N; i++) {
        if (dist[i] == INF) return -1;               /* some node never receives the signal */
        if (dist[i] > ans) ans = dist[i];
    }
    return ans;                                      /* time when the last node receives it */
}

int main() {
    int times[][3] = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    printf("Input: N=4, K=2, times=[[2,1,1],[2,3,1],[3,4,1]]\n");
    printf("Output: %d\n", networkDelay(times, 3, 4, 2));
    printf("With K=1 (node 1 cannot reach others): %d\n", networkDelay(times, 3, 4, 1));
    return 0;
}
