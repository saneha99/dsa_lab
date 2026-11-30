#include <iostream>
#include <vector>
#include <climits>
using namespace std;

const int INF = INT_MAX;

int networkDelay(vector<vector<int> > &times, int N, int K) {
    int E = times.size();
    vector<int> dist(N + 1, INF);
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
    vector<vector<int> > times = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    cout << "Input: N=4, K=2, times=[[2,1,1],[2,3,1],[3,4,1]]\n";
    cout << "Output: " << networkDelay(times, 4, 2) << "\n";
    cout << "With K=1 (node 1 cannot reach others): " << networkDelay(times, 4, 1) << "\n";
    return 0;
}
