#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct edge {
    int v, w;
};

const int MAXN = 10004, INF = 0x7fffffff;
vector<edge> g[MAXN];
ll dis[MAXN];
char vis[MAXN];

void dijkstra(int s, int n) {
    fill(dis, dis + MAXN, INF);
    dis[s] = 0;
    for (int i = 1; i <= n; i++) {
        int u = 0, mind = INF;
        for (int j = 1; j <= n; j++) {
            if (!vis[j] && dis[j] < mind) u = j, mind = dis[j];
        }
        vis[u] = 1;
        for (auto ed : g[u]) {
            int v = ed.v, w = ed.w;
            if (dis[v] > dis[u] + w) dis[v] = dis[u] + w;    
        }
    }
}

int main() {
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }

    dijkstra(s, n);
    int ans = INF;
    for (int i = 1; i <= n; i++) {
        if (dis[i] < INF) {
            cout << dis[i];
        } else cout << ((1ll << 31) - 1);
        cout << ' ';
    }
    return 0;
}