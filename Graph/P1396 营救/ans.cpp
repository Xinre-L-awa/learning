#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

struct edge {
    int v, w;
};
const int MAXN = 10004;
vector<edge> g[MAXN];
int dis[MAXN];
char vis[MAXN];

int main() {
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= m; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        g[x].push_back({y, z});
        g[y].push_back({x, z}); // 这里刚开始没注意是无向图
    }
    
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, a});
    fill(dis, dis + MAXN, 0x7fffffff);
    dis[a] = 0;
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        // cout << "pop " << u << " d=" << d << '\n';
        if (vis[u]) continue;
        vis[u] = 1;

        /* 
        起初状态更新写成了
        for (auto [v, w] : g[u]) {
            dis[v] = max(w, d);
            pq.push({dis[v], v});
        }

        */
        for (auto [v, w] : g[u]) {
            int nd = max(d, w);
            if (nd < dis[v]) {
                dis[v] = nd;
                pq.push({dis[v], v});
                
     //         cout << "  relax " << u << " -> " << v
     // << " w=" << w << " new=" << dis[v] << '\n';
            }
        }
    }

    cout << dis[b];


    return 0;
}